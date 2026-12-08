// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Notifies/ANS_SendGameplayEvent.h"
#include "AbilitySystemGlobals.h"
#include "AbilitySystemComponent.h"

void UANS_SendGameplayEvent::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	SendGameplayEvent(MeshComp, BeginEventTag);
}

void UANS_SendGameplayEvent::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	SendGameplayEvent(MeshComp, EventTag);
}

void UANS_SendGameplayEvent::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	SendGameplayEvent(MeshComp, EndEventTag);
}

void UANS_SendGameplayEvent::SendGameplayEvent(USkeletalMeshComponent* MeshComp, const FGameplayTag& Tag) const
{
	if (!Tag.IsValid() || !MeshComp || !MeshComp->GetOwner())
	{
		return;
	}

	if (UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(MeshComp->GetOwner()))
	{
		FGameplayEventData EventData;
		EventData.EventTag = Tag;
		EventData.Instigator = MeshComp->GetOwner();
		EventData.Target = MeshComp->GetOwner();

		ASC->HandleGameplayEvent(Tag, &EventData);
	}
}
