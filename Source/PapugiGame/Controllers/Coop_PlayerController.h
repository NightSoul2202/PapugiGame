// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Coop_PlayerController.generated.h"

class UUserWidget;
class UInputMappingContext;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnLocalPawnChanged, APawn* /*NewPawn*/);

UCLASS()
class PAPUGIGAME_API ACoop_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ACoop_PlayerController();

	FOnLocalPawnChanged OnLocalPawnChanged;

	virtual void ReceivedPlayer() override;
	virtual void SetPawn(APawn* InPawn) override;
	virtual void AcknowledgePossession(APawn* P) override;
	virtual void OnRep_Pawn() override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Coop|UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> HUDWidgetInstance;

private:
	void EnsureHUDCreated();
	void HandleLocalPawnUpdated(APawn* TargetPawn);
	void RefreshPossessInputContext(APawn* TargetPawn);

	TWeakObjectPtr<UInputMappingContext> ActivePossessIMC;
	TWeakObjectPtr<APawn> LastNotifiedLocalPawn;
};