// Fill out your copyright notice in the Description page of Project Settings.


#include "Equipment/Components/WeaponRecoilComponent.h"
#include "Curves/CurveVector.h"
#include "Engine/World.h"

UWeaponRecoilComponent::UWeaponRecoilComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}

FWeaponRecoilKick UWeaponRecoilComponent::ConsumeNextRecoilKick(bool bIsAiming)
{
	FWeaponRecoilKick Kick;
	Kick.KickInterpSpeed = KickInterpSpeed;
	Kick.RecoverySpeed = RecoverySpeed;

	const UWorld* World = GetWorld();
	if (!World)
	{
		return Kick;
	}

	const float CurrentTime = World->GetTimeSeconds();
	if ((CurrentTime - LastShotTime) > PatternResetTime)
	{
		CurrentShotIndex = 0;
	}
	LastShotTime = CurrentTime;

	if (RecoilPatternCurve)
	{
		const FVector CurveValue = RecoilPatternCurve->GetVectorValue(static_cast<float>(CurrentShotIndex));
		Kick.Yaw = CurveValue.X + FMath::FRandRange(-RandomYawJitter, RandomYawJitter);
		Kick.Pitch = CurveValue.Y;
	}
	else
	{
		Kick.Yaw = FMath::FRandRange(-DefaultYawRange, DefaultYawRange);
		Kick.Pitch = DefaultPitchKick;
	}

	if (bIsAiming)
	{
		Kick.Yaw *= ADSMultiplier;
		Kick.Pitch *= ADSMultiplier;
	}

	CurrentShotIndex++;
	return Kick;
}

void UWeaponRecoilComponent::ResetShotPattern()
{
	CurrentShotIndex = 0;
	LastShotTime = -100.0f;
}


