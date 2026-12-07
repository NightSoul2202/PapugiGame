// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/Coop_PlayerCameraManager.h"
#include "Camera/Modifiers/RecoilCameraModifier.h"
#include "Camera/Modifiers/ADSCameraModifier.h"

ACoop_PlayerCameraManager::ACoop_PlayerCameraManager()
{
	RecoilModifierClass = URecoilCameraModifier::StaticClass();
	ADSModifierClass = UADSCameraModifier::StaticClass();
}

void ACoop_PlayerCameraManager::InitializeFor(APlayerController* PC)
{
	Super::InitializeFor(PC);

	if (!RecoilModifier && RecoilModifierClass)
	{
		RecoilModifier = Cast<URecoilCameraModifier>(AddNewCameraModifier(RecoilModifierClass));
	}

	if (!ADSModifier && ADSModifierClass)
	{
		ADSModifier = Cast<UADSCameraModifier>(AddNewCameraModifier(ADSModifierClass));
	}
}