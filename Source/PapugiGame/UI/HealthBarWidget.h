// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/PawnWidgetBase.h"
#include "HealthBarWidget.generated.h"

UCLASS(Abstract)
class PAPUGIGAME_API UHealthBarWidget : public UPawnWidgetBase
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	virtual void BindToPawn(APawn* NewPawn) override;
	virtual void UnbindFromPawn(APawn* OldPawn) override;

	UFUNCTION()
	void HandleHealthChanged(float CurrentHealth, float MaxHealth);

	UFUNCTION(BlueprintImplementableEvent, Category = "Coop|UI")
	void OnHealthUpdated(float CurrentHealth, float MaxHealth, float HealthPercent);
};
