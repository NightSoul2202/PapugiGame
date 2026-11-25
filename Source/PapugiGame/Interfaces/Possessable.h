// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameplayTagContainer.h"
#include "Possessable.generated.h"

class UInputMappingContext;

UINTERFACE(MinimalAPI, BlueprintType)
class UPossessable : public UInterface
{
	GENERATED_BODY()
};

class PAPUGIGAME_API IPossessable
{
	GENERATED_BODY()

public:
	virtual UInputMappingContext* GetPossessInputMapping() const;
	virtual FGameplayTag GetHUDModeTag() const;
	virtual bool CanPossessed() const;
};
