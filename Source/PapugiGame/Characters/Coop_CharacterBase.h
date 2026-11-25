// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GenericTeamAgentInterface.h"
#include "Core/TeamTypes.h"
#include "GameplayEffectTypes.h"
#include "Coop_CharacterBase.generated.h"

class UAbilitySystemComponent;
class UHealthComponent;

UCLASS(Abstract)
class PAPUGIGAME_API ACoop_CharacterBase : public ACharacter, public IAbilitySystemInterface, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

public:
	ACoop_CharacterBase(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	void InitializeCharacterComponents(UAbilitySystemComponent* ASC);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual FGenericTeamId GetGenericTeamId() const override;
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamId) override;

	UFUNCTION(BlueprintPure, Category = "Coop|Health")
	bool IsDead() const;

protected:
	virtual void BeginPlay() override;

	virtual void OnDeathStarted();

	void DisableCollision();
	void EnableRagdoll();

	UFUNCTION()
	void HandleDeath();

	UFUNCTION()
	void OnRep_IsDead();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coop|Components")
	TObjectPtr<UHealthComponent> HealthComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category = "Coop|Team")
	ETeam Team = ETeam::Neutral;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_IsDead, Category = "Coop|Health")
	bool bIsDead = false;
};
