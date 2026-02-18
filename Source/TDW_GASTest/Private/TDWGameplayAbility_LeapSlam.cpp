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
#include "Engine/OverlapResult.h"
