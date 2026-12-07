// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Coop_CharacterBase.h"
#include "Interfaces/Possessable.h"
#include "InputActionValue.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameplayTagContainer.h"
#include "Coop_PlayerCharacter.generated.h"

class UCameraComponent;
class UInputComponent;
class UInputAction;
class UInputMappingContext;
class UEquipmentComponent;
class UHeroClassComponent;
class UInputConfig;
class UGameplayAbility;

UCLASS()
class PAPUGIGAME_API ACoop_PlayerCharacter : public ACoop_CharacterBase, public IPossessable
{
	GENERATED_BODY()

public:
	ACoop_PlayerCharacter(const FObjectInitializer& ObjectInitializer);

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual UInputMappingContext* GetPossessInputMapping() const override;
	virtual bool CanPossessed() const override;

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

	virtual void OnRep_Controller() override;
	virtual void PawnClientRestart() override;

	virtual FVector GetPawnViewLocation() const override;

	void StopSliding();

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void OnDeathStarted() override;

	void StartCrouching();
	void StopCrouching();
	void Move(const FInputActionValue& InputValue);
	void Look(const FInputActionValue& InputValue);
	void Sprint();
	void StopSprinting();
	void Slide();
	void Interact();
	void Drop();

	void Input_AbilityInputTagPressed(FGameplayTag InputTag);
	void Input_AbilityInputTagReleased(FGameplayTag InputTag);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coop|Components")
	TObjectPtr<UEquipmentComponent> EquipmentComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coop|Components")
	TObjectPtr<UHeroClassComponent> HeroClassComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coop|Camera")
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Coop|Input")
	TObjectPtr<UInputMappingContext> DefaultInputContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Input")
	TObjectPtr<UInputConfig> InputConfig;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Coop|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Coop|Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Coop|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Coop|Input")
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Coop|Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Coop|Input")
	TObjectPtr<UInputAction> SlideAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Coop|Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Coop|Input")
	TObjectPtr<UInputAction> DropAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Abilities")
	TSubclassOf<UGameplayAbility> SprintAbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Abilities")
	TSubclassOf<UGameplayAbility> SlideAbilityClass;

private:
	void InitAbilitySystemAndComponents();

	void ActivateAbilityByClass(TSubclassOf<UGameplayAbility> AbilityClass);
	void CancelAbilityByClass(TSubclassOf<UGameplayAbility> AbilityClass);

	bool bHasInitializedClassAndAbilities = false;
	FGameplayAbilitySpecHandle SprintAbilityHandle;
	FGameplayAbilitySpecHandle SlideAbilityHandle;
};
