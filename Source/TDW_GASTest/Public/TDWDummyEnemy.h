// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemComponent.h"
#include "TDWDummyEnemy.generated.h"


UCLASS()
class TDW_GASTEST_API ATDWDummyEnemy : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ATDWDummyEnemy();
	virtual class UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Abilities")
	class UTDWAbilitySystemComponent* AbilitySystemComponent;

	UPROPERTY()
	class UTDWAttributeSet* AttributeSet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float StartingHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	FLinearColor DamageFlashColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float DamageFlashDuration;
	FTimerHandle DestroyTimer;
	void FinishVoidDeath();

protected:
	virtual void BeginPlay() override;

	void InitializeAbilitySystem();

	void InitializeAttributes();

	void OnHealthChanged(const FOnAttributeChangeData& Data);

	void FlashDamageFeedback();

	UFUNCTION()
	void ResetMeshColor();

private:
	FTimerHandle DamageFlashTimerHandle;
	
	UPROPERTY()
	UMaterialInterface* OriginalMaterial;

	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterialInstance;
};