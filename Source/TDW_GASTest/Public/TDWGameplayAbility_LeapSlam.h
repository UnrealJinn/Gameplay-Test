// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "TDWGameplayAbility.h"
#include "TDWGameplayAbility_LeapSlam.generated.h"


UCLASS()
class TDW_GASTEST_API UTDWGameplayAbility_LeapSlam : public UTDWGameplayAbility
{
	GENERATED_BODY()

public:
	UTDWGameplayAbility_LeapSlam();


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Leap Slam")
	float MaxRange;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Leap Slam")
	float BaseDuration;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Leap Slam")
	float DamageRadius;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Leap Slam")
	float BaseDamage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Leap Slam")
	float MinimumArcHeight;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Leap Slam")
	TSubclassOf<class UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Leap Slam")
	TSubclassOf<class UGameplayEffect> CostEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Leap Slam")
	TSubclassOf<class UGameplayEffect> CooldownEffectClass;
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, 
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, 
		bool bReplicateEndAbility, bool bWasCancelled) override;

	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayTagContainer* SourceTags, 
		const FGameplayTagContainer* TargetTags, 
		FGameplayTagContainer* OptionalRelevantTags) const override;
	UPROPERTY(EditDefaultsOnly, Category = "Leap Slam|VFX")
	class UNiagaraSystem* LaunchEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Leap Slam|VFX")
	class UNiagaraSystem* LandingEffect;

protected:

	bool GetTargetLocation(FVector& OutLocation);
	FVector CalculateArcVelocity(const FVector& Start, const FVector& End, float Duration);
	void PerformLeap(const FVector& TargetLocation);
	UFUNCTION()
	void HandleLanding();
	void ApplyLandingDamage(const FVector& LandingLocation);
	float GetAttackSpeed() const;
private:
	FVector TargetLocationCache;
	FTimerHandle LandingTimerHandle;
	ACharacter* CachedCharacter;
};