// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Attributes/HealthAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

UHealthAttributeSet::UHealthAttributeSet()
{
	InitHealth(100.0f);
	InitMaxHealth(100.0f);
	InitArmor(0.0f);
}

void UHealthAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UHealthAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UHealthAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UHealthAttributeSet, Armor, COND_None, REPNOTIFY_Always);
}

void UHealthAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
}

void UHealthAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));
	}
	else if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		HandleIncomingDamage(Data);
	}
}

void UHealthAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UHealthAttributeSet, Health, OldHealth);
}

void UHealthAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UHealthAttributeSet, MaxHealth, OldMaxHealth);
}

void UHealthAttributeSet::OnRep_Armor(const FGameplayAttributeData& OldArmor)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UHealthAttributeSet, Armor, OldArmor);
}

void UHealthAttributeSet::HandleIncomingDamage(const FGameplayEffectModCallbackData& Data)
{
	const float LocalIncomingDamage = ConsumeIncomingDamage();
	if (LocalIncomingDamage <= 0.0f || GetHealth() <= 0.0f)
	{
		return;
	}

	ApplyDamageToHealth(LocalIncomingDamage);
	NotifyDamageTaken(Data, LocalIncomingDamage);
}

float UHealthAttributeSet::ConsumeIncomingDamage()
{
	const float LocalIncomingDamage = GetIncomingDamage();
	SetIncomingDamage(0.0f);
	return LocalIncomingDamage;
}

void UHealthAttributeSet::ApplyDamageToHealth(float DamageAmount)
{
	const float NewHealth = GetHealth() - DamageAmount;
	SetHealth(FMath::Clamp(NewHealth, 0.0f, GetMaxHealth()));
}

void UHealthAttributeSet::NotifyDamageTaken(const FGameplayEffectModCallbackData& Data, float DamageAmount) const
{
	AActor* InstigatorActor = ResolveDamageInstigator(Data);
	OnDamageTaken.Broadcast(InstigatorActor, DamageAmount);
}

AActor* UHealthAttributeSet::ResolveDamageInstigator(const FGameplayEffectModCallbackData& Data) const
{
	const FGameplayEffectContextHandle& Context = Data.EffectSpec.GetContext();

	if (const UAbilitySystemComponent* SourceASC = Context.GetOriginalInstigatorAbilitySystemComponent())
	{
		if (AActor* AvatarActor = SourceASC->GetAvatarActor())
		{
			return AvatarActor;
		}
	}

	return Context.GetEffectCauser();
}
