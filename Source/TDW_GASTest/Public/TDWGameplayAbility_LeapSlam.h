// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "TDWGameplayAbility.h"
#include "TDWGameplayAbility_LeapSlam.generated.h"

/**
 * Leap Slam Ability - Recreation of Path of Exile's Leap Slam
 * 
 * Features:
 * - Arc-based movement (not teleport)
 * - Obstacle traversal
 * - AoE damage on landing
 * - Duration scales with AttackSpeed attribute
 * 
 * Based on: https://www.poewiki.net/wiki/Leap_Slam
 */
UCLASS()
class TDW_GASTEST_API UTDWGameplayAbility_LeapSlam : public UTDWGameplayAbility
{
	GENERATED_BODY()

};