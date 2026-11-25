// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/Coop_GameState.h"
#include "Net/UnrealNetwork.h"

void ACoop_GameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ACoop_GameState, bFriendlyFireEnabled);
	DOREPLIFETIME(ACoop_GameState, FriendlyFireMultiplier);
}

void ACoop_GameState::SetFriendlyFireEnabled(bool bEnabled)
{
	if (HasAuthority())
	{
		bFriendlyFireEnabled = bEnabled;
	}
}

void ACoop_GameState::SetFriendlyFireMultiplier(float NewMultiplier)
{
	if (HasAuthority())
	{
		FriendlyFireMultiplier = FMath::Max(0.0f, NewMultiplier);
	}
}