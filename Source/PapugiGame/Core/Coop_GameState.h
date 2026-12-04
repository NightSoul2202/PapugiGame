// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "Coop_GameState.generated.h"

UCLASS()
class PAPUGIGAME_API ACoop_GameState : public AGameState
{
	GENERATED_BODY()

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure, Category = "Coop|Rules")
	bool IsFriendlyFireEnabled() const { return bFriendlyFireEnabled; }

	UFUNCTION(BlueprintPure, Category = "Coop|Rules")
	float GetFriendlyFireMultiplier() const { return FriendlyFireMultiplier; }

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Coop|Rules")
	void SetFriendlyFireEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Coop|Rules")
	void SetFriendlyFireMultiplier(float NewMultiplier);

protected:
	UPROPERTY(Replicated, EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Rules")
	bool bFriendlyFireEnabled = true;

	UPROPERTY(Replicated, EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Rules", meta = (ClampMin = "0.0", ClampMax = "2.0"))
	float FriendlyFireMultiplier = 1.0f;
};
