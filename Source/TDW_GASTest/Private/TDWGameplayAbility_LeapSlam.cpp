// Copyright Epic Games, Inc. All Rights Reserved.

#include "TDWGameplayAbility_LeapSlam.h"
#include "TDWAbilitySystemComponent.h"
#include "TDWAttributeSet.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "AbilitySystemInterface.h"
#include "CollisionQueryParams.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "NiagaraFunctionLibrary.h"
#include "Engine/OverlapResult.h"

UTDWGameplayAbility_LeapSlam::UTDWGameplayAbility_LeapSlam()
{
	// Default configuration values
	MaxRange = 1000.0f;
	BaseDuration = 0.8f;
	DamageRadius = 300.0f;
	BaseDamage = 50.0f;
	MinimumArcHeight = 200.0f;

	// Ability settings
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

bool UTDWGameplayAbility_LeapSlam::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	// Check if character is valid and can move
	const ACharacter* Character = Cast<ACharacter>(ActorInfo->AvatarActor.Get());
	if (!Character || !Character->GetCharacterMovement())
	{
		return false;
	}

	// Don't allow if already falling
	if (Character->GetCharacterMovement()->IsFalling())
	{
		return false;
	}

	return true;
}

void UTDWGameplayAbility_LeapSlam::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// Get character
	CachedCharacter = GetCharacterFromActorInfo();
	if (!CachedCharacter)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// Get target location from mouse click
	FVector TargetLocation;
	if (!GetTargetLocation(TargetLocation))
	{
		UE_LOG(LogTemp, Warning, TEXT("LeapSlam: Failed to get target location"));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// Validate distance
	const FVector StartLocation = CachedCharacter->GetActorLocation();
	const float Distance = FVector::Dist2D(StartLocation, TargetLocation);

	if (Distance > MaxRange)
	{
		// Clamp to max range
		FVector Direction = (TargetLocation - StartLocation).GetSafeNormal2D();
		TargetLocation = StartLocation + Direction * MaxRange;
	}

	if (Distance < 100.0f) // Too close, don't leap
	{
		UE_LOG(LogTemp, Warning, TEXT("LeapSlam: Target too close"));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// Perform the leap
	PerformLeap(TargetLocation);
}

void UTDWGameplayAbility_LeapSlam::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	// Clean up timer
	if (LandingTimerHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(LandingTimerHandle);
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

bool UTDWGameplayAbility_LeapSlam::GetTargetLocation(FVector& OutLocation)
{
	APlayerController* PC = Cast<APlayerController>(GetControllerFromActorInfo());
	if (!PC)
	{
		return false;
	}

	// Get mouse cursor hit location
	FHitResult HitResult;
	if (PC->GetHitResultUnderCursor(ECC_Visibility, false, HitResult))
	{
		OutLocation = HitResult.Location;
		return true;
	}

	// Fallback: use direction from cursor
	FVector WorldLocation, WorldDirection;
	if (PC->DeprojectMousePositionToWorld(WorldLocation, WorldDirection))
	{
		// Project onto ground plane
		FVector Start = WorldLocation;
		FVector End = Start + WorldDirection * 10000.0f;

		if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility))
		{
			OutLocation = HitResult.Location;
			return true;
		}
	}

	return false;
}

FVector UTDWGameplayAbility_LeapSlam::CalculateArcVelocity(const FVector& Start, const FVector& End, float Duration)
{
	// Calculate horizontal velocity needed
	FVector Delta = End - Start;
	FVector HorizontalDelta = FVector(Delta.X, Delta.Y, 0.0f);
	FVector HorizontalVelocity = HorizontalDelta / Duration;

	// Calculate vertical velocity for arc
	// Using kinematic equation: displacement = v0*t + 0.5*a*t^2
	// We want minimum arc height
	float Gravity = GetWorld()->GetGravityZ();
	
	// Calculate apex time (halfway through leap)
	float TimeToApex = Duration * 0.5f;
	
	// Vertical velocity needed to reach minimum arc height at apex
	// v = sqrt(2 * g * h)
	float VerticalVelocity = FMath::Sqrt(2.0f * FMath::Abs(Gravity) * MinimumArcHeight);

	// Combine velocities
	FVector LaunchVelocity = HorizontalVelocity;
	LaunchVelocity.Z = VerticalVelocity;

	return LaunchVelocity;
}

void UTDWGameplayAbility_LeapSlam::PerformLeap(const FVector& TargetLocation)
{
	if (!CachedCharacter)
	{
		return;
	}

	TargetLocationCache = TargetLocation;

	const float AttackSpeed = GetAttackSpeed();
	const float ScaledDuration = BaseDuration / FMath::Max(AttackSpeed, 0.1f);

	FVector StartLocation = CachedCharacter->GetActorLocation();
	FVector LaunchVelocity = CalculateArcVelocity(StartLocation, TargetLocation, ScaledDuration);

	CachedCharacter->SetActorEnableCollision(false);

	CachedCharacter->LaunchCharacter(LaunchVelocity, true, true);

	FTimerDelegate LandingDelegate;
	LandingDelegate.BindUObject(this, &UTDWGameplayAbility_LeapSlam::HandleLanding);
	GetWorld()->GetTimerManager().SetTimer(LandingTimerHandle, LandingDelegate, ScaledDuration, false);

	UE_LOG(LogTemp, Log, TEXT("LeapSlam: Launched character with duration %f (AttackSpeed: %f)"), 
		ScaledDuration, AttackSpeed);
	if (LaunchEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(), LaunchEffect, StartLocation);
	}
}

void UTDWGameplayAbility_LeapSlam::HandleLanding()
{
	if (!CachedCharacter)
	{
		return;
	}

	CachedCharacter->SetActorEnableCollision(true);

	FVector LandingLocation = CachedCharacter->GetActorLocation();

	FHitResult GroundHit;
	FVector TraceStart = LandingLocation;
	FVector TraceEnd = LandingLocation - FVector(0, 0, 1000.0f);

	if (GetWorld()->LineTraceSingleByChannel(GroundHit, TraceStart, TraceEnd, ECC_Visibility))
	{
		LandingLocation = GroundHit.Location;
		CachedCharacter->SetActorLocation(LandingLocation);
	}

	ApplyLandingDamage(LandingLocation);

	DrawDebugSphere(GetWorld(), LandingLocation, DamageRadius, 32, FColor::Red, false, 2.0f);

	UE_LOG(LogTemp, Log, TEXT("LeapSlam: Landed at %s"), *LandingLocation.ToString());

	bool bReplicateEndAbility = true;
	bool bWasCancelled = false;
	if (LandingEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(), LandingEffect, LandingLocation, 
			FRotator::ZeroRotator, FVector(3.0f));
	}
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UTDWGameplayAbility_LeapSlam::ApplyLandingDamage(const FVector& LandingLocation)
{
	if (!GetAbilitySystemComponentFromActorInfo())
	{
		return;
	}

	TArray<FOverlapResult> Overlaps;
	FCollisionShape Sphere = FCollisionShape::MakeSphere(DamageRadius);
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(GetAvatarActorFromActorInfo());

	GetWorld()->OverlapMultiByChannel(Overlaps, LandingLocation, FQuat::Identity,
		ECC_Pawn, Sphere, QueryParams);

	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* HitActor = Overlap.GetActor();
		if (!HitActor)
		{
			continue;
		}

		IAbilitySystemInterface* AbilityInterface = Cast<IAbilitySystemInterface>(HitActor);
		if (!AbilityInterface)
		{
			continue;
		}

		UAbilitySystemComponent* TargetASC = AbilityInterface->GetAbilitySystemComponent();
		if (!TargetASC)
		{
			continue;
		}

		if (DamageEffectClass)
		{
			FGameplayEffectContextHandle EffectContext = GetAbilitySystemComponentFromActorInfo()->MakeEffectContext();
			EffectContext.AddSourceObject(GetAvatarActorFromActorInfo());
			EffectContext.AddInstigator(GetAvatarActorFromActorInfo(), GetAvatarActorFromActorInfo());

			FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponentFromActorInfo()->MakeOutgoingSpec(
				DamageEffectClass, GetAbilityLevel(), EffectContext);

			if (SpecHandle.IsValid())
			{
				SpecHandle.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag(FName("Data.Damage")), BaseDamage);

				GetAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(
					*SpecHandle.Data.Get(), TargetASC);

				UE_LOG(LogTemp, Log, TEXT("LeapSlam: Applied %f damage to %s"), BaseDamage, *HitActor->GetName());
			}
		}
	}
}

float UTDWGameplayAbility_LeapSlam::GetAttackSpeed() const
{
	UTDWAttributeSet* AttributeSet = GetAttributeSetFromActorInfo();
	if (AttributeSet)
	{
		return AttributeSet->GetAttackSpeed();
	}
	return 1.0f; 
}