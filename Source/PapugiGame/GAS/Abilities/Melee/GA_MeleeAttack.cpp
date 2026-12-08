#include "GAS/Abilities/Melee/GA_MeleeAttack.h"
#include "Equipment/Core/BaseEquipment.h"
#include "Components/Equipment/EquipmentComponent.h"
#include "Equipment/Components/MeleeComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"

UGA_MeleeAttack::UGA_MeleeAttack()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

bool UGA_MeleeAttack::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	const UMeleeComponent* MeleeComp = GetMeleeComponent();
	return MeleeComp && MeleeComp->MeleeAttackMontage;
}

void UGA_MeleeAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UMeleeComponent* MeleeComp = GetMeleeComponent();
	if (!MeleeComp || !MeleeComp->MeleeAttackMontage)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	HitTargets.Empty();
	bHasPreviousTracePoints = false;
	ComboIndex = 1;
	bComboSaved = false;
	bComboQueuedForCurrentSwing = false;

	if (HasAuthority(&ActivationInfo))
	{
		EnableServerBoneRefresh(ActorInfo);
	}

	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		NAME_None,
		MeleeComp->MeleeAttackMontage,
		1.0f,
		FName("Attack1")
	);
	MontageTask->OnCompleted.AddDynamic(this, &UGA_MeleeAttack::OnMontageCompleted);
	MontageTask->OnInterrupted.AddDynamic(this, &UGA_MeleeAttack::OnMontageCancelled);
	MontageTask->OnCancelled.AddDynamic(this, &UGA_MeleeAttack::OnMontageCancelled);
	MontageTask->ReadyForActivation();

	const FGameplayTag HitBeginTag = FGameplayTag::RequestGameplayTag(FName("Event.Melee.HitWindow.Begin"));
	UAbilityTask_WaitGameplayEvent* HitBeginTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, HitBeginTag);
	HitBeginTask->EventReceived.AddDynamic(this, &UGA_MeleeAttack::OnHitWindowBegin);
	HitBeginTask->ReadyForActivation();

	const FGameplayTag HitTickTag = FGameplayTag::RequestGameplayTag(FName("Event.Melee.HitWindow"));
	UAbilityTask_WaitGameplayEvent* HitTickTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, HitTickTag);
	HitTickTask->EventReceived.AddDynamic(this, &UGA_MeleeAttack::OnHitEventReceived);
	HitTickTask->ReadyForActivation();

	const FGameplayTag HitEndTag = FGameplayTag::RequestGameplayTag(FName("Event.Melee.HitWindow.End"));
	UAbilityTask_WaitGameplayEvent* HitEndTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, HitEndTag);
	HitEndTask->EventReceived.AddDynamic(this, &UGA_MeleeAttack::OnHitWindowEnd);
	HitEndTask->ReadyForActivation();

	const FGameplayTag ComboBeginTag = FGameplayTag::RequestGameplayTag(FName("Event.Melee.ComboWindow.Begin"));
	UAbilityTask_WaitGameplayEvent* ComboBeginTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, ComboBeginTag);
	ComboBeginTask->EventReceived.AddDynamic(this, &UGA_MeleeAttack::OnComboWindowBegin);
	ComboBeginTask->ReadyForActivation();

	const FGameplayTag ComboEndTag = FGameplayTag::RequestGameplayTag(FName("Event.Melee.ComboWindow.End"));
	UAbilityTask_WaitGameplayEvent* ComboEndTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, ComboEndTag);
	ComboEndTask->EventReceived.AddDynamic(this, &UGA_MeleeAttack::OnComboWindowEnd);
	ComboEndTask->ReadyForActivation();

	const FGameplayTag ComboTag = FGameplayTag::RequestGameplayTag(FName("Event.Melee.ComboWindow"));
	UAbilityTask_WaitGameplayEvent* ComboEventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, ComboTag);
	ComboEventTask->EventReceived.AddDynamic(this, &UGA_MeleeAttack::OnComboWindowReceived);
	ComboEventTask->ReadyForActivation();

	StartWaitInputPressTask();
}

void UGA_MeleeAttack::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (HasAuthority(&ActivationInfo))
	{
		RestoreServerBoneRefresh(ActorInfo);
	}

	bHasPreviousTracePoints = false;
	HitTargets.Empty();

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_MeleeAttack::StartWaitInputPressTask()
{
	UAbilityTask_WaitInputPress* WaitPressTask = UAbilityTask_WaitInputPress::WaitInputPress(this, false);
	WaitPressTask->OnPress.AddDynamic(this, &UGA_MeleeAttack::OnComboInputPressed);
	WaitPressTask->ReadyForActivation();
}

void UGA_MeleeAttack::OnComboInputPressed(float TimeWaited)
{
	const FName CurrentSection = GetCurrentMontageSection();
	if (!CurrentSection.IsNone() && CurrentSection != LastComboProcessedSection)
	{
		bComboSaved = true;

		if (ActiveComboWindowSection == CurrentSection)
		{
			TryAdvanceCombo();
		}
	}

	StartWaitInputPressTask();
}

void UGA_MeleeAttack::OnHitWindowBegin(FGameplayEventData EventData)
{
	HitTargets.Empty();
	bHasPreviousTracePoints = false;

	APawn* Pawn = CurrentActorInfo ? Cast<APawn>(CurrentActorInfo->AvatarActor.Get()) : nullptr;
	const UMeleeComponent* MeleeComp = GetMeleeComponent();
	UWorld* World = GetWorld();

	if (!Pawn || !MeleeComp || !World)
	{
		return;
	}

	FVector CurrStart, CurrEnd;
	if (MeleeComp->GetTraceSocketLocations(CurrStart, CurrEnd))
	{
		PrevTraceStart = CurrStart;
		PrevTraceEnd = CurrEnd;
		bHasPreviousTracePoints = true;

		ExecuteSweepSegment(World, Pawn, MeleeComp, CurrStart, CurrEnd);
	}
}

void UGA_MeleeAttack::OnHitEventReceived(FGameplayEventData EventData)
{
	APawn* Pawn = CurrentActorInfo ? Cast<APawn>(CurrentActorInfo->AvatarActor.Get()) : nullptr;
	const UMeleeComponent* MeleeComp = GetMeleeComponent();

	if (!Pawn || !MeleeComp)
	{
		return;
	}

	ProcessSocketTrace(Pawn, MeleeComp);
}

void UGA_MeleeAttack::OnHitWindowEnd(FGameplayEventData EventData)
{
	bHasPreviousTracePoints = false;
}

void UGA_MeleeAttack::OnComboWindowReceived(FGameplayEventData EventData)
{
	TryAdvanceCombo();
}

void UGA_MeleeAttack::OnComboWindowBegin(FGameplayEventData EventData)
{
	ActiveComboWindowSection = GetCurrentMontageSection();
	TryAdvanceCombo();
}

void UGA_MeleeAttack::OnComboWindowEnd(FGameplayEventData EventData)
{
	ActiveComboWindowSection = NAME_None;
}

void UGA_MeleeAttack::ProcessSocketTrace(APawn* Pawn, const UMeleeComponent* MeleeComp)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	/* Start: If we forgot to add socket for start and end of melee part that can do damage : -((for testing) */

	FVector CurrStart, CurrEnd;
	if (!MeleeComp->GetTraceSocketLocations(CurrStart, CurrEnd))
	{
		FVector EyeLoc;
		FRotator EyeRot;
		Pawn->GetActorEyesViewPoint(EyeLoc, EyeRot);
		ExecuteSweepSegment(World, Pawn, MeleeComp, EyeLoc, EyeLoc + (EyeRot.Vector() * MeleeComp->TraceDistance));
		return;
	}

	/* End */

	if (!bHasPreviousTracePoints)
	{
		PrevTraceStart = CurrStart;
		PrevTraceEnd = CurrEnd;
		bHasPreviousTracePoints = true;
		ExecuteSweepSegment(World, Pawn, MeleeComp, CurrStart, CurrEnd);
		return;
	}

	const int32 Substeps = FMath::Clamp(MeleeComp->TraceSubsteps, 2, 8);
	for (int32 Step = 0; Step < Substeps; ++Step)
	{
		const float Alpha = static_cast<float>(Step) / static_cast<float>(Substeps - 1);
		const FVector StepPrev = FMath::Lerp(PrevTraceStart, PrevTraceEnd, Alpha);
		const FVector StepCurr = FMath::Lerp(CurrStart, CurrEnd, Alpha);

		ExecuteSweepSegment(World, Pawn, MeleeComp, StepPrev, StepCurr);
	}

	PrevTraceStart = CurrStart;
	PrevTraceEnd = CurrEnd;
}

void UGA_MeleeAttack::ExecuteSweepSegment(UWorld* World, APawn* Pawn, const UMeleeComponent* MeleeComp, const FVector& SegmentStart, const FVector& SegmentEnd)
{
	TArray<FHitResult> HitResults;
	const FCollisionShape Sphere = FCollisionShape::MakeSphere(MeleeComp->TraceRadius);

	FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(MeleeTrace), false, Pawn);
	if (ABaseEquipment* EquippedItem = GetEquippedItem())
	{
		TraceParams.AddIgnoredActor(EquippedItem);
	}

	const bool bHit = World->SweepMultiByChannel(
		HitResults,
		SegmentStart,
		SegmentEnd,
		FQuat::Identity,
		ECC_Visibility,
		Sphere,
		TraceParams
	);

#if WITH_EDITOR
	if (MeleeComp->bDrawDebugTrace)
	{
		const FColor DebugColor = bHit ? FColor::Green : FColor::Red;
		DrawDebugLine(World, SegmentStart, SegmentEnd, DebugColor, false, 2.35f, 0, 1.5f);
		DrawDebugSphere(World, SegmentEnd, MeleeComp->TraceRadius, 8, DebugColor, false, 2.35f, 0, 0.5f);
	}
#endif

	if (bHit && HasAuthority(&CurrentActivationInfo))
	{
		ApplyDamageToHitTargets(Pawn, MeleeComp, HitResults);
	}
}

void UGA_MeleeAttack::ApplyDamageToHitTargets(APawn* Pawn, const UMeleeComponent* MeleeComp, const TArray<FHitResult>& HitResults)
{
	UAbilitySystemComponent* SourceASC = CurrentActorInfo ? CurrentActorInfo->AbilitySystemComponent.Get() : nullptr;
	if (!SourceASC || !MeleeEffectClass)
	{
		return;
	}

	AActor* EffectCauser = GetEquippedItem() ? static_cast<AActor*>(GetEquippedItem()) : static_cast<AActor*>(Pawn);
	static const FGameplayTag DamageTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));

	for (const FHitResult& Hit : HitResults)
	{
		AActor* TargetActor = Hit.GetActor();
		if (!IsValid(TargetActor) || TargetActor == Pawn || HitTargets.Contains(TargetActor))
		{
			continue;
		}

		if (UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(TargetActor))
		{
			FGameplayEffectContextHandle EffectHandle = SourceASC->MakeEffectContext();
			EffectHandle.AddInstigator(Pawn, EffectCauser);
			EffectHandle.AddHitResult(Hit);

			FGameplayEffectSpecHandle EffectSpec = SourceASC->MakeOutgoingSpec(MeleeEffectClass, 1.0f, EffectHandle);
			if (EffectSpec.IsValid())
			{
				EffectSpec.Data.Get()->SetSetByCallerMagnitude(DamageTag, MeleeComp->BaseDamage);
				SourceASC->ApplyGameplayEffectSpecToTarget(*EffectSpec.Data.Get(), TargetASC);
			}

			HitTargets.Add(TargetActor);
		}
	}
}

UMeleeComponent* UGA_MeleeAttack::GetMeleeComponent() const
{
	if (ABaseEquipment* BaseEquip = GetEquippedItem())
	{
		return BaseEquip->FindComponentByClass<UMeleeComponent>();
	}

	if (CurrentActorInfo && CurrentActorInfo->AvatarActor.IsValid())
	{
		return CurrentActorInfo->AvatarActor->FindComponentByClass<UMeleeComponent>();
	}

	return nullptr;
}

ABaseEquipment* UGA_MeleeAttack::GetEquippedItem() const
{
	if (!CurrentActorInfo || !CurrentActorInfo->AvatarActor.IsValid())
	{
		return nullptr;
	}

	AActor* Avatar = CurrentActorInfo->AvatarActor.Get();
	if (const UEquipmentComponent* EquipComp = Avatar->FindComponentByClass<UEquipmentComponent>())
	{
		return EquipComp->GetCurrentItem();
	}

	return nullptr;
}

void UGA_MeleeAttack::EnableServerBoneRefresh(const FGameplayAbilityActorInfo* ActorInfo)
{
	if (!ActorInfo)
	{
		return;
	}

	if (ACharacter* Character = Cast<ACharacter>(ActorInfo->AvatarActor.Get()))
	{
		if (USkeletalMeshComponent* MeshComp = Character->GetMesh())
		{
			SavedAnimTickOption = MeshComp->VisibilityBasedAnimTickOption;
			MeshComp->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
			bModifiedAnimTickOption = true;
		}
	}
}

void UGA_MeleeAttack::RestoreServerBoneRefresh(const FGameplayAbilityActorInfo* ActorInfo)
{
	if (!bModifiedAnimTickOption || !ActorInfo)
	{
		return;
	}

	if (ACharacter* Character = Cast<ACharacter>(ActorInfo->AvatarActor.Get()))
	{
		if (USkeletalMeshComponent* MeshComp = Character->GetMesh())
		{
			MeshComp->VisibilityBasedAnimTickOption = SavedAnimTickOption;
		}
	}

	bModifiedAnimTickOption = false;
}

FName UGA_MeleeAttack::GetCurrentMontageSection() const
{
	const UMeleeComponent* MeleeComp = GetMeleeComponent();
	UAnimInstance* AnimInstance = CurrentActorInfo ? CurrentActorInfo->GetAnimInstance() : nullptr;

	if (!MeleeComp || !MeleeComp->MeleeAttackMontage || !AnimInstance)
	{
		return NAME_None;
	}

	return AnimInstance->Montage_GetCurrentSection(MeleeComp->MeleeAttackMontage);
}

void UGA_MeleeAttack::TryAdvanceCombo()
{
	if (!bComboSaved)
	{
		return;
	}

	const UMeleeComponent* MeleeComp = GetMeleeComponent();
	if (!MeleeComp || !MeleeComp->MeleeAttackMontage)
	{
		return;
	}

	const FName CurrentSection = GetCurrentMontageSection();
	if (CurrentSection.IsNone() || CurrentSection == LastComboProcessedSection)
	{
		return;
	}

	const int32 TotalSections = MeleeComp->MeleeAttackMontage->CompositeSections.Num();
	if (ComboIndex >= TotalSections)
	{
		return;
	}

	bComboSaved = false;
	LastComboProcessedSection = CurrentSection;
	ActiveComboWindowSection = NAME_None;

	ComboIndex++;
	const FName NextSection = FName(*FString::Printf(TEXT("Attack%d"), ComboIndex));
	MontageSetNextSectionName(CurrentSection, NextSection);
}

void UGA_MeleeAttack::OnMontageCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGA_MeleeAttack::OnMontageCancelled()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}