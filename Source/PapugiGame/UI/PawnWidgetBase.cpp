// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/PawnWidgetBase.h"
#include "Controllers/Coop_PlayerController.h"

void UPawnWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();

	if (ACoop_PlayerController* PC = GetOwningPlayer<ACoop_PlayerController>())
	{
		PC->OnLocalPawnChanged.AddUObject(this, &UPawnWidgetBase::HandlePawnChanged);
		HandlePawnChanged(PC->GetPawn());
	}
}

void UPawnWidgetBase::NativeDestruct()
{
	if (ACoop_PlayerController* PC = GetOwningPlayer<ACoop_PlayerController>())
	{
		PC->OnLocalPawnChanged.RemoveAll(this);
	}

	HandlePawnChanged(nullptr);
	Super::NativeDestruct();
}

void UPawnWidgetBase::HandlePawnChanged(APawn* NewPawn)
{
	if (ObservedPawn.Get() == NewPawn)
	{
		return;
	}

	if (ObservedPawn.IsValid())
	{
		UnbindFromPawn(ObservedPawn.Get());
		ObservedPawn.Reset();
	}

	ObservedPawn = NewPawn;

	if (NewPawn)
	{
		BindToPawn(NewPawn);
	}
}
