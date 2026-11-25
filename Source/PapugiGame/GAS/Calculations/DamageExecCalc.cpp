// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Calculations/DamageExecCalc.h"
#include "GAS/Attributes/HealthAttributeSet.h"
#include "Core/Coop_GameState.h"
#include "AbilitySystemComponent.h"
#include "GenericTeamAgentInterface.h"

struct Coop__DamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(Armor);

	Coop__DamageStatics()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UHealthAttributeSet, Armor, Target, false);
	}
};

static const Coop__DamageStatics& DamageStatics()
{
	static Coop__DamageStatics Statics;
	return Statics;
}


UDamageExecCalc::UDamageExecCalc()
{
	RelevantAttributesToCapture.Add(DamageStatics().ArmorDef);
}

void UDamageExecCalc::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, OUT FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();

	if (!SourceASC || !TargetASC)
	{
		return;
	}

	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	EvaluateParameters.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	float BaseDamage = Spec.GetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag(FName("Data.Damage")), false, 0.0f);
	if (BaseDamage <= 0.0f)
	{
		return;
	}

	AActor* SourceActor = SourceASC->GetAvatarActor();
	AActor* TargetActor = TargetASC->GetAvatarActor();

	if (SourceActor && TargetActor && SourceActor != TargetActor)
	{
		if (FGenericTeamId::GetAttitude(SourceActor, TargetActor) == ETeamAttitude::Friendly)
		{
			const ACoop_GameState* GS = TargetActor->GetWorld() ? TargetActor->GetWorld()->GetGameState<ACoop_GameState>() : nullptr;
			const bool bAllowFF = GS ? GS->IsFriendlyFireEnabled() : false;

			static const FGameplayTag BypassFFTag = FGameplayTag::RequestGameplayTag(FName("Damage.BypassFriendlyFire"), false);
			const bool bBypassFF = BypassFFTag.IsValid() && EvaluateParameters.SourceTags && EvaluateParameters.SourceTags->HasTag(BypassFFTag);

			if (!bAllowFF && !bBypassFF)
			{
				return;
			}

			if (GS && !bBypassFF)
			{
				BaseDamage *= GS->GetFriendlyFireMultiplier();
			}
		}
	}

	float Armor = 0.0f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().ArmorDef, EvaluateParameters, Armor);
	Armor = FMath::Max(Armor, 0.0f);

	const float DamageMitigation = 100.0f / (100.0f + Armor);
	const float FinalDamage = FMath::Max(BaseDamage * DamageMitigation, 0.0f);

	if (FinalDamage > 0.0f)
	{
		OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
			UHealthAttributeSet::GetIncomingDamageAttribute(),
			EGameplayModOp::Additive,
			FinalDamage
		));
	}
}
