// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/Modifiers/RecoilCameraModifier.h"

URecoilCameraModifier::URecoilCameraModifier()
{
	bDisabled = true;
}

void URecoilCameraModifier::AddRecoil(AActor* SourceViewTarget, float PitchKick, float YawKick, float KickInterpSpeed, float RecoverySpeed)
{
	if (!SourceViewTarget)
	{
		return;
	}

	if (ActiveViewTarget.Get() != SourceViewTarget)
	{
		ResetRecoil();
		ActiveViewTarget = SourceViewTarget;
	}

	TargetRecoil.X += YawKick;
	TargetRecoil.Y += PitchKick;

	ActiveKickInterpSpeed = FMath::Max(1.0f, KickInterpSpeed);
	ActiveRecoverySpeed = FMath::Max(0.1f, RecoverySpeed);

	EnableModifier();
}

void URecoilCameraModifier::ResetRecoil()
{
	TargetRecoil = FVector2D::ZeroVector;
	CurrentRecoil = FVector2D::ZeroVector;
	ActiveViewTarget.Reset();
	DisableModifier(true);
}

bool URecoilCameraModifier::ProcessViewRotation(AActor* ViewTarget, float DeltaTime, FRotator& OutViewRotation, FRotator& OutDeltaRot)
{
	if (ViewTarget != ActiveViewTarget.Get())
	{
		ResetRecoil();
		return false;
	}

	if (CurrentRecoil.Y > 0.0f && OutDeltaRot.Pitch < 0.0f)
	{
		const float Compensated = FMath::Min(CurrentRecoil.Y, -OutDeltaRot.Pitch);
		CurrentRecoil.Y -= Compensated;
		TargetRecoil.Y = FMath::Max(0.0f, TargetRecoil.Y - Compensated);
	}

	TargetRecoil = FMath::Vector2DInterpTo(TargetRecoil, FVector2D::ZeroVector, DeltaTime, ActiveRecoverySpeed);
	const FVector2D NewRecoil = FMath::Vector2DInterpTo(CurrentRecoil, TargetRecoil, DeltaTime, ActiveKickInterpSpeed);
	const FVector2D RecoilDelta = NewRecoil - CurrentRecoil;
	CurrentRecoil = NewRecoil;

	OutDeltaRot.Pitch += RecoilDelta.Y;
	OutDeltaRot.Yaw += RecoilDelta.X;

	if (CurrentRecoil.IsNearlyZero(0.01f) && TargetRecoil.IsNearlyZero(0.01f))
	{
		ResetRecoil();
	}

	return false;
}
