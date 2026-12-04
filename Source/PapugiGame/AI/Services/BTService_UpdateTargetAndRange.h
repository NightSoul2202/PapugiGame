// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_UpdateTargetAndRange.generated.h"

UCLASS()
class PAPUGIGAME_API UBTService_UpdateTargetAndRange : public UBTService
{
	GENERATED_BODY()

public:
	UBTService_UpdateTargetAndRange();

protected:
	virtual void InitializeFromAsset(UBehaviorTree& Asset) override;
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, Category = "Coop|Blackboard")
	FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, Category = "Coop|Blackboard")
	FBlackboardKeySelector LastKnownLocationKey;

	UPROPERTY(EditAnywhere, Category = "Coop|Blackboard")
	FBlackboardKeySelector IsInAttackRangeKey;

	UPROPERTY(EditAnywhere, Category = "Coop|Combat", meta = (ClampMin = "10.0"))
	float FallbackAttackRange = 150.0f;

private:
	float ResolveAttackRange(const APawn* ControlledPawn) const;

};
