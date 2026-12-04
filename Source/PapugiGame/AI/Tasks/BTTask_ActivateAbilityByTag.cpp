// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/BTTask_ActivateAbilityByTag.h"
#include "AIController.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Abilities/GameplayAbility.h"

UBTTask_ActivateAbilityByTag::UBTTask_ActivateAbilityByTag()
{
	NodeName = TEXT("Activate Ability By Tag");
	bNotifyTaskFinished = true;
}

uint16 UBTTask_ActivateAbilityByTag::GetInstanceMemorySize() const
{
	return sizeof(FBTActivateAbilityMemory);
}

EBTNodeResult::Type UBTTask_ActivateAbilityByTag::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (!AbilityTag.IsValid())
	{
		return EBTNodeResult::Failed;
	}

	AAIController* AICon = OwnerComp.GetAIOwner();
	APawn* Pawn = AICon ? AICon->GetPawn() : nullptr;
	UAbilitySystemComponent* ASC = Pawn ? UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Pawn) : nullptr;
	if (!ASC)
	{
		return EBTNodeResult::Failed;
	}

	FGameplayAbilitySpecHandle MatchingHandle;
	{
		FScopedAbilityListLock ActiveScopeLock(*ASC);
		for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
		{
			if (Spec.Ability && Spec.Ability->GetAssetTags().HasTag(AbilityTag))
			{
				MatchingHandle = Spec.Handle;
				break;
			}
		}
	}

	if (!MatchingHandle.IsValid())
	{
		return EBTNodeResult::Failed;
	}

	FBTActivateAbilityMemory* Memory = CastInstanceNodeMemory<FBTActivateAbilityMemory>(NodeMemory);
	Memory->CachedASC = ASC;
	Memory->ActiveSpecHandle = MatchingHandle;

	TWeakObjectPtr<UBehaviorTreeComponent> WeakOwnerComp(&OwnerComp);
	Memory->AbilityEndedDelegateHandle = ASC->OnAbilityEnded.AddLambda(
		[this, WeakOwnerComp, MatchingHandle](const FAbilityEndedData& EndedData)
		{
			if (EndedData.AbilitySpecHandle == MatchingHandle && WeakOwnerComp.IsValid())
			{
				const EBTNodeResult::Type Result = EndedData.bWasCancelled ? EBTNodeResult::Failed : EBTNodeResult::Succeeded;
				FinishLatentTask(*WeakOwnerComp.Get(), Result);
			}
		});

	const bool bActivated = ASC->TryActivateAbility(MatchingHandle);
	if (!bActivated)
	{
		CleanupDelegate(Memory);
		return EBTNodeResult::Failed;
	}

	const FGameplayAbilitySpec* ActiveSpec = ASC->FindAbilitySpecFromHandle(MatchingHandle);
	if (!ActiveSpec || !ActiveSpec->IsActive())
	{
		CleanupDelegate(Memory);
		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type UBTTask_ActivateAbilityByTag::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	FBTActivateAbilityMemory* Memory = CastInstanceNodeMemory<FBTActivateAbilityMemory>(NodeMemory);
	CleanupDelegate(Memory);

	if (UAbilitySystemComponent* ASC = Memory->CachedASC.Get())
	{
		if (Memory->ActiveSpecHandle.IsValid())
		{
			ASC->CancelAbilityHandle(Memory->ActiveSpecHandle);
		}
	}

	return EBTNodeResult::Aborted;
}

void UBTTask_ActivateAbilityByTag::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);

	FBTActivateAbilityMemory* Memory = CastInstanceNodeMemory<FBTActivateAbilityMemory>(NodeMemory);
	CleanupDelegate(Memory);
	Memory->CachedASC.Reset();
	Memory->ActiveSpecHandle = FGameplayAbilitySpecHandle();
}

FString UBTTask_ActivateAbilityByTag::GetStaticDescription() const
{
	return FString::Printf(TEXT("Activate GAS Ability: %s"), AbilityTag.IsValid() ? *AbilityTag.ToString() : TEXT("None"));
}

void UBTTask_ActivateAbilityByTag::CleanupDelegate(FBTActivateAbilityMemory* Memory) const
{
	if (!Memory)
	{
		return;
	}

	if (UAbilitySystemComponent* ASC = Memory->CachedASC.Get())
	{
		if (Memory->AbilityEndedDelegateHandle.IsValid())
		{
			ASC->OnAbilityEnded.Remove(Memory->AbilityEndedDelegateHandle);
		}
	}

	Memory->AbilityEndedDelegateHandle.Reset();
}
