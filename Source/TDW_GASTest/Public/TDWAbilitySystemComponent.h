// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "TDWAbilitySystemComponent.generated.h"

UCLASS()
class TDW_GASTEST_API UTDWAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UTDWAbilitySystemComponent();

	virtual void BeginPlay() override;

	void GrantDefaultAbilities(const TArray<TSubclassOf<UGameplayAbility>>& DefaultAbilities);

	void ApplyDefaultEffects(const TArray<TSubclassOf<UGameplayEffect>>& DefaultEffects);

	void InitializeAttributes(UDataTable* DataTable);

protected:

	UPROPERTY()
	TArray<FGameplayAbilitySpecHandle> GrantedAbilityHandles;
};