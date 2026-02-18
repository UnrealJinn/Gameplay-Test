// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemComponent.h"
#include "TDWDummyEnemy.generated.h"

/**
 * Simple dummy enemy for testing abilities
 * Implements IAbilitySystemInterface to receive damage
 * Provides visual feedback when taking damage
 */
UCLASS()
class TDW_GASTEST_API ATDWDummyEnemy : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	
};