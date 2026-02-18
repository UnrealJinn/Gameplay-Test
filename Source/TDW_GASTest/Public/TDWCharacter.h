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

	// ===================================
	// ABILITY SYSTEM INTERFACE
	// ===================================

	/** Returns the ability system component */
	virtual class UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	// ===================================
	// COMPONENTS
	// ===================================

	/** The ability system component for this character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Abilities")
	class UTDWAbilitySystemComponent* AbilitySystemComponent;

	/** The attribute set for this character */
	UPROPERTY()
	class UTDWAttributeSet* AttributeSet;

	// ===================================
	// ABILITY CONFIGURATION
	// ===================================

	/** Default abilities to grant this character */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	TArray<TSubclassOf<class UGameplayAbility>> DefaultAbilities;

	/** Default effects to apply on spawn (for initial attribute values) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	TArray<TSubclassOf<class UGameplayEffect>> DefaultEffects;

	// ===================================
	// INITIALIZATION
	// ===================================

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	
	// ===================================
	// ENHANCED INPUT
	// ===================================

	/** MappingContext for Enhanced Input */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* DefaultMappingContext;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* MoveAction;

	/** Set Destination (Click) Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* SetDestinationClickAction;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/**
	 * Initializes the ability system component and grants default abilities
	 * Called on server and client
	 */
	void InitializeAbilitySystem();

	/**
	 * Grants default abilities to the character
	 */
	void GrantDefaultAbilities();

	/**
	 * Applies default effects (initial attribute values)
	 */
	void ApplyDefaultEffects();

	/**
	 * Binds abilities to input
	 */
	void BindAbilityInput();
protected:
	// ... existing functions ...

	// ===================================
	// INPUT HANDLERS
	// ===================================

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for click-to-move input */
	void OnSetDestinationTriggered();
	void OnSetDestinationReleased();

private:
	// Flag to ensure ability system is only initialized once
	bool bAbilitySystemInitialized;
	// Click-to-move tracking
	FVector CachedDestination;
	float FollowTime;
};