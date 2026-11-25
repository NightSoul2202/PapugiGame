// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PawnWidgetBase.generated.h"

UCLASS(Abstract)
class PAPUGIGAME_API UPawnWidgetBase : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	virtual void BindToPawn(APawn* NewPawn) {}
	virtual void UnbindFromPawn(APawn* OldPawn) {}

private:
	void HandlePawnChanged(APawn* NewPawn);

	TWeakObjectPtr<APawn> ObservedPawn;
};
