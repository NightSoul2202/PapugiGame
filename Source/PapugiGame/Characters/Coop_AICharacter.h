// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Coop_CharacterBase.h"
#include "Interfaces/AIAgent.h"
#include "Coop_AICharacter.generated.h"

class UAbilitySystemComponent;
class UHealthAttributeSet;
class UMovementAttributeSet;
class UEnemyDataAsset;
class UGameplayEffect;
class UEquipmentComponent;

UCLASS()
class PAPUGIGAME_API ACoop_AICharacter : public ACoop_CharacterBase, public IAIAgent
{
	GENERATED_BODY()
	
public:
	ACoop_AICharacter(const FObjectInitializer& ObjectInitializer);

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual UBehaviorTree* GetBehaviorTree() const override;

	UFUNCTION(BlueprintPure, Category = "Coop|AI")
	const UEnemyDataAsset* GetEnemyData() const;

protected:
	virtual void BeginPlay() override;
	virtual void OnDeathStarted() override;

	void InitializeAIStatsAndAbilities();
	void ApplyStartupEffect(TSubclassOf<UGameplayEffect> EffectClass);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coop|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coop|Attributes")
	TObjectPtr<UHealthAttributeSet> HealthAttributeSet;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coop|Attributes")
	TObjectPtr<UMovementAttributeSet> MovementAttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|AI")
	TObjectPtr<UEnemyDataAsset> EnemyData;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coop|Components")
	TObjectPtr<UEquipmentComponent> EquipmentComponent;
};
