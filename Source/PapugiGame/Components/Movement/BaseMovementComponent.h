// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayEffectTypes.h"
#include "BaseMovementComponent.generated.h"

class UAbilitySystemComponent;

UCLASS()
class PAPUGIGAME_API UBaseMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()
	
public:
	virtual void InitializeMovementComponent(UAbilitySystemComponent* ASC);

protected:
	virtual void OnMoveSpeedChanged(const FOnAttributeChangeData& Data);
};
