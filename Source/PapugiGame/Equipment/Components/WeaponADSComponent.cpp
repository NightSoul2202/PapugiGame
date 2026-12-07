// Fill out your copyright notice in the Description page of Project Settings.


#include "Equipment/Components/WeaponADSComponent.h"

UWeaponADSComponent::UWeaponADSComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

float UWeaponADSComponent::GetZoomMagnification() const
{
	return ZoomMagnification;
}

void UWeaponADSComponent::SetZoomMagnification(float NewZoom)
{
	ZoomMagnification = FMath::Clamp(NewZoom, 1.0f, 8.0f);
}
