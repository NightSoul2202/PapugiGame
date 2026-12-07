// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraModifier.h"
#include "RecoilCameraModifier.generated.h"

UCLASS()
class PAPUGIGAME_API URecoilCameraModifier : public UCameraModifier
{
	GENERATED_BODY()
	
public:
	URecoilCameraModifier();

	UFUNCTION(BlueprintCallable, Category = "Coop|Recoil")
	void AddRecoil(AActor* SourceViewTarget, float PitchKick, float YawKick, float KickInterpSpeed = 20.0f, float RecoverySpeed = 8.0f);

	UFUNCTION(BlueprintCallable, Category = "Coop|Recoil")
	void ResetRecoil();

	virtual bool ProcessViewRotation(AActor* ViewTarget, float DeltaTime, FRotator& OutViewRotation, FRotator& OutDeltaRot) override;

private:
	TWeakObjectPtr<AActor> ActiveViewTarget;

	FVector2D TargetRecoil = FVector2D::ZeroVector;
	FVector2D CurrentRecoil = FVector2D::ZeroVector;

	float ActiveKickInterpSpeed = 20.0f;
	float ActiveRecoverySpeed = 8.0f;
};
