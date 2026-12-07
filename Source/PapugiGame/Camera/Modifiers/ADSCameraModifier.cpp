// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/Modifiers/ADSCameraModifier.h"

UADSCameraModifier::UADSCameraModifier()
{
	bDisabled = true;
}

void UADSCameraModifier::StartADS(AActor* SourceViewTarget, float InTargetZoomMagnification, float InInterpSpeed)
{
	if (!SourceViewTarget)
	{
		return;
	}

	if (ActiveViewTarget.Get() != SourceViewTarget)
	{
		CurrentADSAlpha = 0.0f;
		ActiveViewTarget = SourceViewTarget;
	}

	TargetZoomMagnification = FMath::Clamp(InTargetZoomMagnification, 1.0f, 8.0f);
	CurrentInterpSpeed = FMath::Max(1.0f, InInterpSpeed);
	bIsAiming = true;

	EnableModifier();
}

void UADSCameraModifier::StopADS()
{
	bIsAiming = false;
}

void UADSCameraModifier::ResetADS()
{
	bIsAiming = false;
	CurrentADSAlpha = 0.0f;
	ActiveViewTarget.Reset();
	DisableModifier(true);
}

float UADSCameraModifier::GetCurrentADSAlpha() const
{
	return CurrentADSAlpha;
}

bool UADSCameraModifier::ModifyCamera(float DeltaTime, FMinimalViewInfo& InOutPOV)
{
	AActor* CurrentViewTarget = CameraOwner ? CameraOwner->GetViewTarget() : nullptr;
	if (!CurrentViewTarget || CurrentViewTarget != ActiveViewTarget.Get())
	{
		ResetADS();
		return false;
	}

	const float TargetAlpha = bIsAiming ? 1.0f : 0.0f;
	CurrentADSAlpha = FMath::FInterpTo(CurrentADSAlpha, TargetAlpha, DeltaTime, CurrentInterpSpeed);

	const float TargetFOV = CalculateZoomedFOV(InOutPOV.FOV, TargetZoomMagnification);
	InOutPOV.FOV = FMath::Lerp(InOutPOV.FOV, TargetFOV, CurrentADSAlpha);

	if (!bIsAiming && FMath::IsNearlyZero(CurrentADSAlpha, 0.005f))
	{
		ResetADS();
	}

	return false;
}

float UADSCameraModifier::CalculateZoomedFOV(float BaseFOV, float ZoomMagnification)
{
	const float SafeZoom = FMath::Max(1.0f, ZoomMagnification);
	if (FMath::IsNearlyEqual(SafeZoom, 1.0f))
	{
		return BaseFOV;
	}

	const float HalfBaseFOVRad = FMath::DegreesToRadians(BaseFOV * 0.5f);
	const float ZoomedFOVRad = 2.0f * FMath::Atan(FMath::Tan(HalfBaseFOVRad) / SafeZoom);
	return FMath::Clamp(FMath::RadiansToDegrees(ZoomedFOVRad), 5.0f, 120.0f);
}
