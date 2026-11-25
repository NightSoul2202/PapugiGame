// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/PawnWidgetBase.h"
#include "WeaponAmmoWidget.generated.h"

class ABaseEquipment;
class UAmmoComponent;

UCLASS(Abstract)
class PAPUGIGAME_API UWeaponAmmoWidget : public UPawnWidgetBase
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void BindToPawn(APawn* NewPawn) override;
	virtual void UnbindFromPawn(APawn* OldPawn) override;

	UFUNCTION()
	void HandleEquipmentChanged(ABaseEquipment* NewEquipment);

	UFUNCTION()
	void HandleAmmoChanged(int32 CurrentAmmo, int32 MaxAmmo);

	UFUNCTION(BlueprintImplementableEvent, Category = "Coop|UI")
	void OnAmmoUpdated(int32 CurrentAmmo, int32 MaxAmmo);

private:
	void UnbindFromAmmo();

	TWeakObjectPtr<UAmmoComponent> ObservedAmmoComponent;
};
