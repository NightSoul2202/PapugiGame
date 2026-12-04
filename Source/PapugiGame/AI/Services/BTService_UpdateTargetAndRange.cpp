// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Services/BTService_UpdateTargetAndRange.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Perception/AIPerceptionComponent.h"
#include "Characters/Coop_CharacterBase.h"
#include "Equipment/Components/MeleeComponent.h"

UBTService_UpdateTargetAndRange::UBTService_UpdateTargetAndRange()
{
	NodeName = TEXT("Update Target And Range");
	Interval = 0.25f;
	RandomDeviation = 0.05f;

	TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateTargetAndRange, TargetActorKey), AActor::StaticClass());
	LastKnownLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateTargetAndRange, LastKnownLocationKey));
	IsInAttackRangeKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateTargetAndRange, IsInAttackRangeKey));
}

void UBTService_UpdateTargetAndRange::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);

	if (const UBlackboardData* BBAsset = GetBlackboardAsset())
	{
		TargetActorKey.ResolveSelectedKey(*BBAsset);
		LastKnownLocationKey.ResolveSelectedKey(*BBAsset);
		IsInAttackRangeKey.ResolveSelectedKey(*BBAsset);
	}
}

void UBTService_UpdateTargetAndRange::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AAIController* AICon = OwnerComp.GetAIOwner();
	APawn* ControlledPawn = AICon ? AICon->GetPawn() : nullptr;
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	UAIPerceptionComponent* PerceptionComp = AICon ? AICon->GetPerceptionComponent() : nullptr;

	if (!ControlledPawn || !BB || !PerceptionComp)
	{
		return;
	}

	TArray<AActor*> PerceivedActors;
	PerceptionComp->GetCurrentlyPerceivedActors(nullptr, PerceivedActors);

	AActor* BestTarget = nullptr;
	float BestDistSq = TNumericLimits<float>::Max();
	const FVector MyLocation = ControlledPawn->GetActorLocation();

	for (AActor* Candidate : PerceivedActors)
	{
		if (!IsValid(Candidate) || AICon->GetTeamAttitudeTowards(*Candidate) != ETeamAttitude::Hostile)
		{
			continue;
		}

		if (const ACoop_CharacterBase* CoopChar = Cast<const ACoop_CharacterBase>(Candidate))
		{
			if (CoopChar->IsDead())
			{
				continue;
			}
		}

		const float DistSq = FVector::DistSquared(MyLocation, Candidate->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			BestTarget = Candidate;
		}
	}

	if (BestTarget)
	{
		BB->SetValueAsObject(TargetActorKey.SelectedKeyName, BestTarget);
		BB->SetValueAsVector(LastKnownLocationKey.SelectedKeyName, BestTarget->GetActorLocation());

		const float AttackRange = ResolveAttackRange(ControlledPawn);
		BB->SetValueAsBool(IsInAttackRangeKey.SelectedKeyName, BestDistSq <= FMath::Square(AttackRange));
	}
	else
	{
		BB->ClearValue(TargetActorKey.SelectedKeyName);
		BB->SetValueAsBool(IsInAttackRangeKey.SelectedKeyName, false);
	}
}

float UBTService_UpdateTargetAndRange::ResolveAttackRange(const APawn* ControlledPawn) const
{
	if (const UMeleeComponent* MeleeComp = ControlledPawn->FindComponentByClass<UMeleeComponent>())
	{
		return MeleeComp->TraceDistance;
	}

	return FallbackAttackRange;
}
