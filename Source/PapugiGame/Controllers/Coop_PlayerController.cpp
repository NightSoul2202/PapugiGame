// Fill out your copyright notice in the Description page of Project Settings.


#include "Controllers/Coop_PlayerController.h"
#include "Camera/Coop_PlayerCameraManager.h"
#include "Interfaces/Possessable.h"
#include "Blueprint/UserWidget.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"

ACoop_PlayerController::ACoop_PlayerController()
{
	PlayerCameraManagerClass = ACoop_PlayerCameraManager::StaticClass();
}

void ACoop_PlayerController::BeginPlay()
{
	Super::BeginPlay();

	HandleLocalPawnUpdated(GetPawn());
}

void ACoop_PlayerController::ReceivedPlayer()
{
	Super::ReceivedPlayer();

	HandleLocalPawnUpdated(GetPawn());
}

void ACoop_PlayerController::SetPawn(APawn* InPawn)
{
	Super::SetPawn(InPawn);

	HandleLocalPawnUpdated(InPawn);
}

void ACoop_PlayerController::AcknowledgePossession(APawn* P)
{
	Super::AcknowledgePossession(P);

	HandleLocalPawnUpdated(P);
}

void ACoop_PlayerController::OnRep_Pawn()
{
	Super::OnRep_Pawn();

	HandleLocalPawnUpdated(GetPawn());
}

void ACoop_PlayerController::EnsureHUDCreated()
{
	if (IsLocalController() && !HUDWidgetInstance && HUDWidgetClass)
	{
		HUDWidgetInstance = CreateWidget<UUserWidget>(this, HUDWidgetClass);
		if (HUDWidgetInstance)
		{
			HUDWidgetInstance->AddToViewport();
		}
	}
}

void ACoop_PlayerController::HandleLocalPawnUpdated(APawn* TargetPawn)
{
	if (!IsLocalController())
	{
		return;
	}

	EnsureHUDCreated();
	RefreshPossessInputContext(TargetPawn);

	if (LastNotifiedLocalPawn.Get() != TargetPawn)
	{
		LastNotifiedLocalPawn = TargetPawn;
		OnLocalPawnChanged.Broadcast(TargetPawn);
	}
}

void ACoop_PlayerController::RefreshPossessInputContext(APawn* TargetPawn)
{
	UEnhancedInputLocalPlayerSubsystem* InputSystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!InputSystem)
	{
		return;
	}

	UInputMappingContext* DesiredIMC = nullptr;
	if (const IPossessable* Possessable = Cast<IPossessable>(TargetPawn))
	{
		DesiredIMC = Possessable->GetPossessInputMapping();
	}

	if (ActivePossessIMC.Get() == DesiredIMC)
	{
		return;
	}

	if (ActivePossessIMC.IsValid())
	{
		InputSystem->RemoveMappingContext(ActivePossessIMC.Get());
		ActivePossessIMC.Reset();
	}

	if (DesiredIMC)
	{
		InputSystem->AddMappingContext(DesiredIMC, 0);
		ActivePossessIMC = DesiredIMC;
	}
}