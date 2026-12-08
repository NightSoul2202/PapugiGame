// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GameplayTagContainer.h"
#include "ANS_SendGameplayEvent.generated.h"

UCLASS(meta = (DisplayName = "Send Gameplay Event (State)"))
class PAPUGIGAME_API UANS_SendGameplayEvent : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coop|GAS")
	FGameplayTag BeginEventTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coop|GAS")
	FGameplayTag EventTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coop|GAS")
	FGameplayTag EndEventTag;

	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

private:
	void SendGameplayEvent(USkeletalMeshComponent* MeshComp, const FGameplayTag& Tag) const;
};
