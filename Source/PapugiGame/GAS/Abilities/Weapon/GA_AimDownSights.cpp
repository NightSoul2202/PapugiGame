// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Abilities/Weapon/GA_AimDownSights.h"
#include "Components/Equipment/EquipmentComponent.h"
#include "Equipment/Core/BaseEquipment.h"
#include "Equipment/Components/WeaponADSComponent.h"
#include "Camera/Coop_PlayerCameraManager.h"
#include "Camera/Modifiers/ADSCameraModifier.h"
#include "Abilities/Tasks/AbilityTask_WaitInputRelease.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/PlayerController.h"


UGA_AimDownSights::UGA_AimDownSights()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

bool UGA_AimDownSights::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	return GetWeaponADSComponent(ActorInfo) != nullptr;
}

void UGA_AimDownSights::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UWeaponADSComponent* ADSComp = GetWeaponADSComponent(ActorInfo);
	if (!ADSComp)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	const TSubclassOf<UGameplayEffect> SlowdownClass = ADSComp->CustomSlowdownEffect ? ADSComp->CustomSlowdownEffect : DefaultSlowdownEffect;
	if (SlowdownClass)
	{
		FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(SlowdownClass, 1.0f);
		if (SpecHandle.IsValid())
		{
			ActiveSlowdownHandle = ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, SpecHandle);
		}
	}

	if (ActorInfo && ActorInfo->IsLocallyControlledPlayer())
	{
		if (UADSCameraModifier* ADSModifier = GetADSCameraModifier(ActorInfo))
		{
			const APlayerController* PC = ActorInfo->PlayerController.Get();
			AActor* ViewTarget = (PC && PC->GetViewTarget()) ? PC->GetViewTarget() : ActorInfo->AvatarActor.Get();
			ADSModifier->StartADS(ViewTarget, ADSComp->GetZoomMagnification(), ADSComp->AimInterpSpeed);
		}
	}

	if (ADSComp->ADSMontage)
	{
		UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
			this,
			NAME_None,
			ADSComp->ADSMontage,
			ADSComp->ADSMontagePlayRate,
			NAME_None,
			true
		);
		MontageTask->ReadyForActivation();
	}

	if (!bToggleADS)
	{
		UAbilityTask_WaitInputRelease* WaitReleaseTask = UAbilityTask_WaitInputRelease::WaitInputRelease(this, true);
		WaitReleaseTask->OnRelease.AddDynamic(this, &UGA_AimDownSights::OnInputReleased);
		WaitReleaseTask->ReadyForActivation();
	}
}

void UGA_AimDownSights::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (ActiveSlowdownHandle.IsValid() && ActorInfo && ActorInfo->AbilitySystemComponent.IsValid())
	{
		ActorInfo->AbilitySystemComponent->RemoveActiveGameplayEffect(ActiveSlowdownHandle);
		ActiveSlowdownHandle.Invalidate();
	}

	if (ActorInfo && ActorInfo->IsLocallyControlledPlayer())
	{
		if (UADSCameraModifier* ADSModifier = GetADSCameraModifier(ActorInfo))
		{
			ADSModifier->StopADS();
		}
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_AimDownSights::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputPressed(Handle, ActorInfo, ActivationInfo);

	if (bToggleADS)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
	}
}

void UGA_AimDownSights::OnInputReleased(float TimeHeld)
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

UWeaponADSComponent* UGA_AimDownSights::GetWeaponADSComponent(const FGameplayAbilityActorInfo* ActorInfo) const
{
	if (!ActorInfo || !ActorInfo->AvatarActor.IsValid())
	{
		return nullptr;
	}
	
	const UEquipmentComponent* EquipComp = ActorInfo->AvatarActor->FindComponentByClass<UEquipmentComponent>();
	ABaseEquipment* EquippedItem = EquipComp ? EquipComp->GetCurrentItem() : nullptr;

	return EquippedItem ? EquippedItem->FindComponentByClass<UWeaponADSComponent>() : nullptr;
}

UADSCameraModifier* UGA_AimDownSights::GetADSCameraModifier(const FGameplayAbilityActorInfo* ActorInfo) const
{
	if (!ActorInfo || !ActorInfo->PlayerController.IsValid())
	{
		return nullptr;
	}

	const ACoop_PlayerCameraManager* CamManager = Cast<ACoop_PlayerCameraManager>(ActorInfo->PlayerController->PlayerCameraManager);
	return CamManager ? CamManager->GetADSModifier() : nullptr;
}