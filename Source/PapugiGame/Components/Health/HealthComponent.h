// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayEffectTypes.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCharacterDeathSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDamageTaken, AActor*, InstigatorActor, float, DamageAmount);

class UAbilitySystemComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PAPUGIGAME_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UHealthComponent();

	UPROPERTY(BlueprintAssignable, Category = "Coop|Health")
	FOnCharacterDeathSignature OnCharacterDeathDelegate;

	UPROPERTY(BlueprintAssignable, Category = "Coop|Health")
	FOnHealthChanged OnHealthChangedDelegate;

	UPROPERTY(BlueprintAssignable, Category = "Coop|Health")
	FOnDamageTaken OnDamageTakenDelegate;

	void InitializeHealthComponent(UAbilitySystemComponent* ASC);

	UFUNCTION(BlueprintPure, Category = "Coop|Health")
	float GetCurrentHealth() const;

	UFUNCTION(BlueprintPure, Category = "Coop|Health")
	float GetMaxHealth() const;

protected: 
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void OnHealthChanged(const FOnAttributeChangeData& Data);
	virtual void OnMaxHealthChanged(const FOnAttributeChangeData& Data);
	void HandleDamageTaken(AActor* InstigatorActor, float DamageAmount);

private:
	void InitHealth(UAbilitySystemComponent* ASC);
	void UnbindFromASC();

	TWeakObjectPtr<UAbilitySystemComponent> CachedASC;
};
