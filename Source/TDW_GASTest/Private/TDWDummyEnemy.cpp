// Copyright Epic Games, Inc. All Rights Reserved.

#include "TDWDummyEnemy.h"
#include "TDWAbilitySystemComponent.h"
#include "TDWAttributeSet.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ATDWDummyEnemy::ATDWDummyEnemy()
{
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystemComponent = CreateDefaultSubobject<UTDWAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	AttributeSet = CreateDefaultSubobject<UTDWAttributeSet>(TEXT("AttributeSet"));

	StartingHealth = 100.0f;
	DamageFlashColor = FLinearColor::Red;
	DamageFlashDuration = 0.2f;

	GetCharacterMovement()->bOrientRotationToMovement = false;
	bUseControllerRotationYaw = false;
}

void ATDWDummyEnemy::BeginPlay()
{
	Super::BeginPlay();

	InitializeAbilitySystem();
	InitializeAttributes();

	if (GetMesh() && GetMesh()->GetNumMaterials() > 0)
	{
		OriginalMaterial = GetMesh()->GetMaterial(0);
		
		if (OriginalMaterial)
		{
			DynamicMaterialInstance = UMaterialInstanceDynamic::Create(OriginalMaterial, this);
			GetMesh()->SetMaterial(0, DynamicMaterialInstance);
		}
	}
}

UAbilitySystemComponent* ATDWDummyEnemy::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ATDWDummyEnemy::InitializeAbilitySystem()
{
	if (!AbilitySystemComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("TDWDummyEnemy: AbilitySystemComponent is null!"));
		return;
	}

	// Initialize avatar actor
	AbilitySystemComponent->InitAbilityActorInfo(this, this);

	UE_LOG(LogTemp, Log, TEXT("TDWDummyEnemy: Ability system initialized"));
}

void ATDWDummyEnemy::InitializeAttributes()
{
	if (!AbilitySystemComponent || !AttributeSet)
	{
		return;
	}

	FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
	EffectContext.AddSourceObject(this);

	AttributeSet->SetHealth(StartingHealth);
	AttributeSet->SetMaxHealth(StartingHealth);

	AttributeSet->SetMana(0.0f);
	AttributeSet->SetMaxMana(0.0f);

	AttributeSet->SetAttackSpeed(1.0f);

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AttributeSet->GetHealthAttribute())
		.AddUObject(this, &ATDWDummyEnemy::OnHealthChanged);

	UE_LOG(LogTemp, Log, TEXT("TDWDummyEnemy: Attributes initialized - Health: %f"), StartingHealth);
}

void ATDWDummyEnemy::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	float DamageAmount = Data.OldValue - Data.NewValue;
	
	if (DamageAmount > 0.0f)
	{
		FlashDamageFeedback();

		UE_LOG(LogTemp, Log, TEXT("TDWDummyEnemy: Took %f damage. Health: %f/%f"), 
			DamageAmount, Data.NewValue, AttributeSet->GetMaxHealth());

		if (Data.NewValue <= 0.0f)
		{
			UE_LOG(LogTemp, Warning, TEXT("TDWDummyEnemy: DIED!"));

			GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			GetMesh()->SetSimulatePhysics(true);
			GetMesh()->SetPhysicsLinearVelocity(FVector::ZeroVector);
			GetWorld()->GetTimerManager().SetTimer(DestroyTimer, this, &ATDWDummyEnemy::FinishVoidDeath, 2.0f, false);
			
		}
	}
}
void ATDWDummyEnemy::FinishVoidDeath()
{
	Destroy();
}
void ATDWDummyEnemy::FlashDamageFeedback()
{
	if (!DynamicMaterialInstance)
	{
		return;
	}

	DynamicMaterialInstance->SetVectorParameterValue(FName("BaseColor"), DamageFlashColor);

	if (DamageFlashTimerHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(DamageFlashTimerHandle);
	}

	GetWorld()->GetTimerManager().SetTimer(
		DamageFlashTimerHandle,
		this,
		&ATDWDummyEnemy::ResetMeshColor,
		DamageFlashDuration,
		false
	);
}

void ATDWDummyEnemy::ResetMeshColor()
{
	if (DynamicMaterialInstance && OriginalMaterial)
	{
		DynamicMaterialInstance->SetVectorParameterValue(FName("BaseColor"), FLinearColor::White);
	}
}

