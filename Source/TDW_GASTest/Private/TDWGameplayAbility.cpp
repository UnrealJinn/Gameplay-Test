// Copyright Epic Games, Inc. All Rights Reserved.

#include "TDWGameplayAbility.h"
#include "TDWAbilitySystemComponent.h"
#include "TDWAttributeSet.h"
#include "GameFramework/Character.h"

UTDWGameplayAbility::UTDWGameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bActivateOnInput = true;
	InputID = 0;
}

void UTDWGameplayAbility::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);

	if (bActivateOnInput)
	{
		if (ActorInfo && !Spec.IsActive())
		{
			ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle, false);
		}
	}
}

ACharacter* UTDWGameplayAbility::GetCharacterFromActorInfo() const
{
	return Cast<ACharacter>(GetAvatarActorFromActorInfo());
}

AController* UTDWGameplayAbility::GetControllerFromActorInfo() const
{
	if (CurrentActorInfo)
	{
		return CurrentActorInfo->PlayerController.Get();
	}
	return nullptr;
}

UTDWAbilitySystemComponent* UTDWGameplayAbility::GetTDWAbilitySystemComponentFromActorInfo() const
{
	return Cast<UTDWAbilitySystemComponent>(GetAbilitySystemComponentFromActorInfo());
}

UTDWAttributeSet* UTDWGameplayAbility::GetAttributeSetFromActorInfo() const
{
	if (CurrentActorInfo && CurrentActorInfo->AbilitySystemComponent.IsValid())
	{
		const UAttributeSet* AttributeSet = CurrentActorInfo->AbilitySystemComponent->GetAttributeSet(UTDWAttributeSet::StaticClass());
		return const_cast<UTDWAttributeSet*>(Cast<UTDWAttributeSet>(AttributeSet));
	}
	return nullptr;
}