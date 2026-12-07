// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WeaponRecoilComponent.generated.h"

class UCurveVector;

USTRUCT(BlueprintType)
struct FWeaponRecoilKick
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	float Pitch = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	float Yaw = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	float KickInterpSpeed = 20.0f;

	UPROPERTY(BlueprintReadOnly)
	float RecoverySpeed = 8.0f;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PAPUGIGAME_API UWeaponRecoilComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UWeaponRecoilComponent();

	UFUNCTION(BlueprintCallable, Category = "Coop|Recoil")
	FWeaponRecoilKick ConsumeNextRecoilKick(bool bIsAiming = false);

	UFUNCTION(BlueprintCallable, Category = "Coop|Recoil")
	void ResetShotPattern();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Recoil")
	TObjectPtr<UCurveVector> RecoilPatternCurve;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Recoil")
	float DefaultPitchKick = 1.2f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Recoil")
	float DefaultYawRange = 0.35f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Recoil", meta = (ClampMin = "0.0"))
	float RandomYawJitter = 0.15f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Recoil", meta = (ClampMin = "1.0"))
	float KickInterpSpeed = 20.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Recoil", meta = (ClampMin = "0.1"))
	float RecoverySpeed = 8.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Recoil", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float ADSMultiplier = 0.6f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Recoil", meta = (ClampMin = "0.05"))
	float PatternResetTime = 0.35f;

private:
	int32 CurrentShotIndex = 0;
	float LastShotTime = -100.0f;
};
