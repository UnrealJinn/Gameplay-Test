// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "TDWGameplayAbility.generated.h"

UCLASS()
class TDW_GASTEST_API UTDWGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UTDWGameplayAbility();

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Ability")
	int32 InputID;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Ability")
	bool bActivateOnInput;

	UFUNCTION(BlueprintCallable, Category = "Ability")
	class ACharacter* GetCharacterFromActorInfo() const;
	
	UFUNCTION(BlueprintCallable, Category = "Ability")
	AController* GetControllerFromActorInfo() const;
	
	UFUNCTION(BlueprintCallable, Category = "Ability")
	class UTDWAbilitySystemComponent* GetTDWAbilitySystemComponentFromActorInfo() const;

	UFUNCTION(BlueprintCallable, Category = "Ability")
	class UTDWAttributeSet* GetAttributeSetFromActorInfo() const;

protected:
	
	virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
};