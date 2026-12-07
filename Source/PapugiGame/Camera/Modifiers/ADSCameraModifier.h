// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraModifier.h"
#include "ADSCameraModifier.generated.h"

UCLASS()
class PAPUGIGAME_API UADSCameraModifier : public UCameraModifier
{
	GENERATED_BODY()
	
public: 
	UADSCameraModifier();

	UFUNCTION(BlueprintCallable, Category = "Coop|ADS")
	void StartADS(AActor* SourceViewTarget, float InTargetFOV, float InInterpSpeed = 14.0f);

	UFUNCTION(BlueprintCallable, Category = "Coop|ADS")
	void StopADS();

	UFUNCTION(BlueprintCallable, Category = "Coop|ADS")
	void ResetADS();

	UFUNCTION(BlueprintPure, Category = "Coop|ADS")
	float GetCurrentADSAlpha() const;

	virtual bool ModifyCamera(float DeltaTime, FMinimalViewInfo& InOutPOV) override;

private:
	static float CalculateZoomedFOV(float BaseFOV, float ZoomMagnification);

	TWeakObjectPtr<AActor> ActiveViewTarget;

	bool bIsAiming = false;
	float CurrentADSAlpha = 0.0f;
	float TargetZoomMagnification = 1.0f;
	float CurrentInterpSpeed = 14.0f;
};
