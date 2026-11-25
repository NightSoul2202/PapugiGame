// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "AIAgent.generated.h"

class UBehaviorTree;

UINTERFACE(MinimalAPI, BlueprintType)
class UAIAgent : public UInterface
{
	GENERATED_BODY()
};

class PAPUGIGAME_API IAIAgent
{
	GENERATED_BODY()

public:
	virtual UBehaviorTree* GetBehaviorTree() const { return nullptr; }
};
