// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WeaponAmmoWidget.h"
#include "Components/Equipment/EquipmentComponent.h"
#include "Equipment/Core/BaseEquipment.h"
#include "Equipment/Components/AmmoComponent.h"
#include "GameFramework/Pawn.h"

void UWeaponAmmoWidget::NativeConstruct()
{
	SetVisibility(ESlateVisibility::Collapsed);

	Super::NativeConstruct();
}

void UWeaponAmmoWidget::BindToPawn(APawn* NewPawn)
{
	if (UEquipmentComponent* EquipComp = NewPawn->FindComponentByClass<UEquipmentComponent>())
	{
		EquipComp->OnEquipmentChanged.RemoveDynamic(this, &UWeaponAmmoWidget::HandleEquipmentChanged);
		EquipComp->OnEquipmentChanged.AddDynamic(this, &UWeaponAmmoWidget::HandleEquipmentChanged);

		HandleEquipmentChanged(EquipComp->GetCurrentItem());
	}
	else
	{
		HandleEquipmentChanged(nullptr);
	}
}

void UWeaponAmmoWidget::UnbindFromPawn(APawn* OldPawn)
{
	UnbindFromAmmo();

	if (UEquipmentComponent* EquipComp = OldPawn->FindComponentByClass<UEquipmentComponent>())
	{
		EquipComp->OnEquipmentChanged.RemoveDynamic(this, &UWeaponAmmoWidget::HandleEquipmentChanged);
	}

	SetVisibility(ESlateVisibility::Collapsed);
}

void UWeaponAmmoWidget::HandleEquipmentChanged(ABaseEquipment* NewEquipment)
{
	UnbindFromAmmo();

	if (NewEquipment)
	{
		if (UAmmoComponent* AmmoComp = NewEquipment->FindComponentByClass<UAmmoComponent>())
		{
			ObservedAmmoComponent = AmmoComp;
			AmmoComp->OnAmmoChanged.RemoveDynamic(this, &UWeaponAmmoWidget::HandleAmmoChanged);
			AmmoComp->OnAmmoChanged.AddDynamic(this, &UWeaponAmmoWidget::HandleAmmoChanged);

			SetVisibility(ESlateVisibility::SelfHitTestInvisible);
			HandleAmmoChanged(AmmoComp->CurrentAmmo, AmmoComp->MaxAmmo);
			return;
		}
	}

	SetVisibility(ESlateVisibility::Collapsed);
}

void UWeaponAmmoWidget::HandleAmmoChanged(int32 CurrentAmmo, int32 MaxAmmo)
{
	OnAmmoUpdated(CurrentAmmo, MaxAmmo);
}

void UWeaponAmmoWidget::UnbindFromAmmo()
{
	if (ObservedAmmoComponent.IsValid())
	{
		ObservedAmmoComponent->OnAmmoChanged.RemoveDynamic(this, &UWeaponAmmoWidget::HandleAmmoChanged);
		ObservedAmmoComponent.Reset();
	}
}