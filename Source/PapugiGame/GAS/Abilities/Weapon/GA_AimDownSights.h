// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GA_AimDownSights.generated.h"

class UWeaponADSComponent;
class UGameplayEffect;
class UADSCameraModifier;

UCLASS()
class PAPUGIGAME_API UGA_AimDownSights : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UGA_AimDownSights();

protected:
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const override;
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|ADS")
	bool bToggleADS = true;

	UFUNCTION()
	void OnInputReleased(float TimeHeld);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|ADS")
	TSubclassOf<UGameplayEffect> DefaultSlowdownEffect;

private:
	UWeaponADSComponent* GetWeaponADSComponent(const FGameplayAbilityActorInfo* ActorInfo) const;
	UADSCameraModifier* GetADSCameraModifier(const FGameplayAbilityActorInfo* ActorInfo) const;

	FActiveGameplayEffectHandle ActiveSlowdownHandle;
};
