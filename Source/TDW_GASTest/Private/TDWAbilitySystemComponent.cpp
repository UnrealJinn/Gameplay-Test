// Copyright Epic Games, Inc. All Rights Reserved.

#include "TDWAbilitySystemComponent.h"
#include "TDWGameplayAbility.h"

UTDWAbilitySystemComponent::UTDWAbilitySystemComponent()
{
	SetIsReplicatedByDefault(true);
	ReplicationMode = EGameplayEffectReplicationMode::Mixed;
}

void UTDWAbilitySystemComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UTDWAbilitySystemComponent::GrantDefaultAbilities(const TArray<TSubclassOf<UGameplayAbility>>& DefaultAbilities)
{
	if (!IsOwnerActorAuthoritative())
	{
		return;
	}

	for (const TSubclassOf<UGameplayAbility>& AbilityClass : DefaultAbilities)
	{
		if (AbilityClass)
		{
			FGameplayAbilitySpec AbilitySpec(AbilityClass, 1, INDEX_NONE, GetOwner());
		
			FGameplayAbilitySpecHandle Handle = GiveAbility(AbilitySpec);
			GrantedAbilityHandles.Add(Handle);

			UE_LOG(LogTemp, Log, TEXT("Granted ability: %s"), *AbilityClass->GetName());
		}
	}
}

void UTDWAbilitySystemComponent::ApplyDefaultEffects(const TArray<TSubclassOf<UGameplayEffect>>& DefaultEffects)
{
	if (!IsOwnerActorAuthoritative())
	{
		return;
	}

	FGameplayEffectContextHandle EffectContext = MakeEffectContext();
	EffectContext.AddSourceObject(GetOwner());

	for (const TSubclassOf<UGameplayEffect>& EffectClass : DefaultEffects)
	{
		if (EffectClass)
		{
			FGameplayEffectSpecHandle SpecHandle = MakeOutgoingSpec(EffectClass, 1, EffectContext);
			if (SpecHandle.IsValid())
			{
				ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
				UE_LOG(LogTemp, Log, TEXT("Applied default effect: %s"), *EffectClass->GetName());
			}
		}
	}
}

void UTDWAbilitySystemComponent::InitializeAttributes(UDataTable* DataTable)
{
	if (DataTable)
	{
		UE_LOG(LogTemp, Warning, TEXT("DataTable attribute initialization not fully implemented in test"));
	}
}