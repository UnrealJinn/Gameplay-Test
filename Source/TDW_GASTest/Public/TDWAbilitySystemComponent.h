// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "TDWAbilitySystemComponent.generated.h"

/**
 * Custom Ability System Component for TDW ARPG
 * Extends base GAS functionality with project-specific features
 * Provides centralized location for ARPG ability system logic
 */
UCLASS()
class TDW_GASTEST_API UTDWAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UTDWAbilitySystemComponent();


protected:
	// Stores handles to granted abilities for potential removal later
	UPROPERTY()
	TArray<FGameplayAbilitySpecHandle> GrantedAbilityHandles;
};