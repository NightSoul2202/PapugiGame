// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "Coop_PlayerCameraManager.generated.h"

class URecoilCameraModifier;
class UADSCameraModifier;

UCLASS()
class PAPUGIGAME_API ACoop_PlayerCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()
	
public:
	ACoop_PlayerCameraManager();

	virtual void InitializeFor(APlayerController* PC) override;

	UFUNCTION(BlueprintPure, Category = "Coop|Camera")
	URecoilCameraModifier* GetRecoilModifier() const { return RecoilModifier; }

	UADSCameraModifier* GetADSModifier() const { return ADSModifier; }

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Coop|Camera")
	TSubclassOf<URecoilCameraModifier> RecoilModifierClass;

	UPROPERTY(EditDefaultsOnly, Category = "Coop|Camera")
	TSubclassOf<UADSCameraModifier> ADSModifierClass;

private:
	UPROPERTY(Transient)
	TObjectPtr<URecoilCameraModifier> RecoilModifier;

	UPROPERTY(Transient)
	TObjectPtr<UADSCameraModifier> ADSModifier;
};
