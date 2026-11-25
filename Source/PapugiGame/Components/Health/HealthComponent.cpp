// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Health/HealthComponent.h"
#include "AbilitySystemComponent.h"
#include "GAS/Attributes/HealthAttributeSet.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnbindFromASC();
	Super::EndPlay(EndPlayReason);
}

void UHealthComponent::InitializeHealthComponent(UAbilitySystemComponent* ASC)
{
	if (!ASC)
	{
		return;
	}

	UnbindFromASC();
	CachedASC = ASC;

	ASC->GetGameplayAttributeValueChangeDelegate(UHealthAttributeSet::GetHealthAttribute())
		.AddUObject(this, &UHealthComponent::OnHealthChanged);

	ASC->GetGameplayAttributeValueChangeDelegate(UHealthAttributeSet::GetMaxHealthAttribute())
		.AddUObject(this, &UHealthComponent::OnMaxHealthChanged);

	if (const UHealthAttributeSet* HealthSet = ASC->GetSet<UHealthAttributeSet>())
	{
		HealthSet->OnDamageTaken.AddUObject(this, &UHealthComponent::HandleDamageTaken);
	}

	InitHealth(ASC);
}

void UHealthComponent::UnbindFromASC()
{
	if (UAbilitySystemComponent* ASC = CachedASC.Get())
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UHealthAttributeSet::GetHealthAttribute()).RemoveAll(this);
		ASC->GetGameplayAttributeValueChangeDelegate(UHealthAttributeSet::GetMaxHealthAttribute()).RemoveAll(this);

		if (const UHealthAttributeSet* HealthSet = ASC->GetSet<UHealthAttributeSet>())
		{
			HealthSet->OnDamageTaken.RemoveAll(this);
		}
	}

	CachedASC.Reset();
}

float UHealthComponent::GetCurrentHealth() const
{
	return CachedASC.IsValid() ? CachedASC->GetNumericAttribute(UHealthAttributeSet::GetHealthAttribute()) : 0.0f;
}

float UHealthComponent::GetMaxHealth() const
{
	return CachedASC.IsValid() ? CachedASC->GetNumericAttribute(UHealthAttributeSet::GetMaxHealthAttribute()) : 0.0f;
}

void UHealthComponent::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	if (UAbilitySystemComponent* ASC = CachedASC.Get())
	{
		const float MaxHealth = ASC->GetNumericAttribute(UHealthAttributeSet::GetMaxHealthAttribute());
		OnHealthChangedDelegate.Broadcast(Data.NewValue, MaxHealth);
	}

	if (Data.NewValue <= 0.0f && Data.OldValue > 0.0f)
	{
		OnCharacterDeathDelegate.Broadcast();
	}
}

void UHealthComponent::OnMaxHealthChanged(const FOnAttributeChangeData& Data)
{
	if (UAbilitySystemComponent* ASC = CachedASC.Get())
	{
		const float CurrentHealth = ASC->GetNumericAttribute(UHealthAttributeSet::GetHealthAttribute());
		OnHealthChangedDelegate.Broadcast(CurrentHealth, Data.NewValue);
	}
}

void UHealthComponent::HandleDamageTaken(AActor* InstigatorActor, float DamageAmount)
{
	OnDamageTakenDelegate.Broadcast(InstigatorActor, DamageAmount);
}

void UHealthComponent::InitHealth(UAbilitySystemComponent* ASC)
{
	float CurrentHealth = ASC->GetNumericAttribute(UHealthAttributeSet::GetHealthAttribute());
	float MaxHealth = ASC->GetNumericAttribute(UHealthAttributeSet::GetMaxHealthAttribute());

	OnHealthChangedDelegate.Broadcast(CurrentHealth, MaxHealth);
}
