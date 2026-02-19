// Copyright Epic Games, Inc. All Rights Reserved.

#include "TDWCharacter.h"
#include "TDWAbilitySystemComponent.h"
#include "TDWAttributeSet.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "TDWGameplayAbility_LeapSlam.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

ATDWCharacter::ATDWCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	AbilitySystemComponent = CreateDefaultSubobject<UTDWAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UTDWAttributeSet>(TEXT("AttributeSet"));

	bAbilitySystemInitialized = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 640.0f, 0.0f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	CachedDestination = FVector::ZeroVector;
	FollowTime = 0.0f;
	GetCharacterMovement()->MaxWalkSpeed = 600.0f;
	GetCharacterMovement()->MaxAcceleration = 2048.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2048.0f;
	
}

void ATDWCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = 
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
			UE_LOG(LogTemp, Warning, TEXT("TDWCharacter: Added Input Mapping Context"));
		}
	}
}


void ATDWCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Force animation update during AI movement
	if (GetCharacterMovement())
	{
		FVector Velocity = GetVelocity();
		float Speed = Velocity.Size();
		
		// If moving but animation might not be playing
		if (Speed > 0.0f)
		{
			// Force the animation blueprint to update
			if (GetMesh() && GetMesh()->GetAnimInstance())
			{
				GetMesh()->GetAnimInstance()->Montage_Stop(0.0f);
			}
		}
	}
}

UAbilitySystemComponent* ATDWCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ATDWCharacter::InitializeAbilitySystem()
{
	if (bAbilitySystemInitialized)
	{
		return;
	}

	if (!AbilitySystemComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("TDWCharacter: AbilitySystemComponent is null!"));
		return;
	}

	if (HasAuthority())
	{
		GrantDefaultAbilities();
		ApplyDefaultEffects();
	}

	bAbilitySystemInitialized = true;

	UE_LOG(LogTemp, Log, TEXT("TDWCharacter: Ability system initialized"));
}

void ATDWCharacter::GrantDefaultAbilities()
{
	if (!HasAuthority() || !AbilitySystemComponent)
	{
		return;
	}
	AbilitySystemComponent->GrantDefaultAbilities(DefaultAbilities);
}

void ATDWCharacter::ApplyDefaultEffects()
{
	if (!HasAuthority() || !AbilitySystemComponent)
	{
		return;
	}
	AbilitySystemComponent->ApplyDefaultEffects(DefaultEffects);
}

void ATDWCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATDWCharacter::Move);
			UE_LOG(LogTemp, Warning, TEXT("TDWCharacter: Bound Move action"));

			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Triggered, 
				this, &ATDWCharacter::OnSetDestinationTriggered);
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Completed, 
				this, &ATDWCharacter::OnSetDestinationReleased);
			UE_LOG(LogTemp, Warning, TEXT("TDWCharacter: Bound Click action"));
			EnhancedInputComponent->BindAction(LeapSlamAction, ETriggerEvent::Started, 
				this, &ATDWCharacter::OnLeapSlamTriggered);
		}
	BindAbilityInput();
}

void ATDWCharacter::OnLeapSlamTriggered()
{
	if (!AbilitySystemComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("No AbilitySystemComponent!"));
		return;
	}

	// Get mouse cursor location
	FHitResult Hit;
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !PC->GetHitResultUnderCursor(ECC_Visibility, true, Hit))
	{
		return;
	}

	// Search for Leap Slam ability by name
	FGameplayAbilitySpec* AbilitySpec = nullptr;
	
	for (FGameplayAbilitySpec& Spec : AbilitySystemComponent->GetActivatableAbilities())
	{
		if (Spec.Ability)
		{
			FString AbilityName = Spec.Ability->GetClass()->GetName();
			
			// Check if name contains "LeapSlam"
			if (AbilityName.Contains(TEXT("LeapSlam")))
			{
				AbilitySpec = &Spec;
				UE_LOG(LogTemp, Warning, TEXT("Found: %s"), *AbilityName);
				break;
			}
		}
	}

	if (!AbilitySpec)
	{
		UE_LOG(LogTemp, Error, TEXT("Leap Slam not found!"));
		return;
	}

	// Try to activate
	if (AbilitySystemComponent->TryActivateAbility(AbilitySpec->Handle))
	{
		UE_LOG(LogTemp, Warning, TEXT("Leap Slam activated!"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed (cooldown/mana?)"));
	}
}


void ATDWCharacter::Move(const FInputActionValue& Value)
{
	
	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ATDWCharacter::OnSetDestinationTriggered()
{
	FollowTime += GetWorld()->GetDeltaSeconds();
	
	FHitResult Hit;
	bool bHitSuccessful = false;
	
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		bHitSuccessful = PC->GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, Hit);
	}
	if (bHitSuccessful)
	{
		CachedDestination = Hit.Location;
	}
}

void ATDWCharacter::OnSetDestinationReleased()
{
	if (FollowTime <= 0.3f)
	{
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			UAIBlueprintHelperLibrary::SimpleMoveToLocation(PC, CachedDestination);
			UE_LOG(LogTemp, Warning, TEXT("Moving to: %s"), *CachedDestination.ToString());
		}
	}

	FollowTime = 0.0f;
}
void ATDWCharacter::BindAbilityInput()
{
	if (!AbilitySystemComponent)
	{
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("TDWCharacter: Ability input binding ready"));
}