// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WeaponADSComponent.generated.h"

class UGameplayEffect;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PAPUGIGAME_API UWeaponADSComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UWeaponADSComponent();

	UFUNCTION(BlueprintPure, Category = "Coop|ADS")
	float GetZoomMagnification() const;

	UFUNCTION(BlueprintCallable, Category = "Coop|ADS")
	void SetZoomMagnification(float NewZoom);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|ADS", meta = (ClampMin = "1.0", ClampMax = "8.0"))
	float ZoomMagnification = 1.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|ADS", meta = (ClampMin = "1.0"))
	float AimInterpSpeed = 14.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|ADS", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float ADSSpreadMultiplier = 0.2f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|ADS")
	FName SightSocketName = FName("SightSocket");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|ADS")
	TSubclassOf<UGameplayEffect> CustomSlowdownEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|ADS|Animation")
	TObjectPtr<UAnimMontage> ADSMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|ADS|Animation", meta = (ClampMin = "0.1"))
	float ADSMontagePlayRate = 1.0f;
		
};
