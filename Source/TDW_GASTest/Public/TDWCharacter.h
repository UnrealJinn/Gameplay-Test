#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "InputActionValue.h"
#include "AbilitySystemComponent.h"
#include "TDWCharacter.generated.h"

UCLASS()
class TDW_GASTEST_API ATDWCharacter : public ACharacter, public IAbilitySystemInterface  // ← CORRECT
{
	GENERATED_BODY()
    
public:
	ATDWCharacter();

	virtual class UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Abilities")
	class UTDWAbilitySystemComponent* AbilitySystemComponent;

	UPROPERTY()
	class UTDWAttributeSet* AttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	TArray<TSubclassOf<class UGameplayAbility>> DefaultAbilities;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	TArray<TSubclassOf<class UGameplayEffect>> DefaultEffects;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* DefaultMappingContext;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* MoveAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* SetDestinationClickAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* LeapSlamAction;

protected:
	virtual void BeginPlay() override;
	void Tick(float DeltaTime);
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	void InitializeAbilitySystem();

	void GrantDefaultAbilities();


	void ApplyDefaultEffects();

	void OnLeapSlamTriggered();
	void BindAbilityInput();
protected:

	void Move(const FInputActionValue& Value);

	void OnSetDestinationTriggered();
	void OnSetDestinationReleased();

private:
	
	bool bAbilitySystemInitialized;
	
	FVector CachedDestination;
	float FollowTime;
};