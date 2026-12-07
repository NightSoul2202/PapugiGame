// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Abilities/Weapon/GA_WeaponFire.h"
#include "Equipment/Components/AmmoComponent.h"
#include "GameplayEffect.h"
#include "Equipment/Components/FirearmComponent.h"
#include "Components/Equipment/EquipmentComponent.h"
#include "Equipment/Core/BaseEquipment.h"
#include "Kismet/KismetSystemLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Equipment/Components/WeaponRecoilComponent.h"
#include "Equipment/Components/WeaponADSComponent.h"
#include "Camera/Coop_PlayerCameraManager.h"
#include "Camera/Modifiers/RecoilCameraModifier.h"
#include "GameFramework/PlayerController.h"


UGA_WeaponFire::UGA_WeaponFire()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;

    AmmoCost = 1;
    LastFireTime = 0.0f;
    CurrentBurstShotsFired = 0;
}

bool UGA_WeaponFire::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
    if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
    {
        return false;
    }

    UFirearmComponent* FirearmComp = GetFirearmComponent();
    if (!FirearmComp)
    {
        return false;
    }

    if (const UAmmoComponent* AmmoComp = GetWeaponAmmoComponent())
    {
        if (AmmoComp->CurrentAmmo < AmmoCost)
        {
            return false;
        }
    }

    return CanShotAfterLastFire(GetFireRate());
}

void UGA_WeaponFire::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
    }

    UFirearmComponent* FirearmComp = GetFirearmComponent();
    if (!FirearmComp)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    CurrentBurstShotsFired = 0;

    OnFireTick();

    if (!IsActive())
    {
        return;
    }

    if (FirearmComp->CurrentFireMode == EFireMode::Single)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
        return;
    }

    SetAutoFireTimer(GetFireRate());
}

void UGA_WeaponFire::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(FireTimerHandle);
    }

    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_WeaponFire::InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
    Super::InputReleased(Handle, ActorInfo, ActivationInfo);   

    UFirearmComponent* FirearmComponent = GetFirearmComponent();

    if (FirearmComponent && FirearmComponent->CurrentFireMode == EFireMode::Auto)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
    }
}

UAmmoComponent* UGA_WeaponFire::GetWeaponAmmoComponent() const
{
    ABaseEquipment* CurrentItem = GetEquippedItem();
   
    return (CurrentItem) ? CurrentItem->FindComponentByClass<UAmmoComponent>() : nullptr;
}

UFirearmComponent* UGA_WeaponFire::GetFirearmComponent() const
{
    ABaseEquipment* CurrentItem = GetEquippedItem();

    return (CurrentItem) ? CurrentItem->FindComponentByClass<UFirearmComponent>() : nullptr;
}

bool UGA_WeaponFire::PerformHitTrace(FHitResult& OutHitResult, float InWeaponRange) const
{
    if (!CurrentActorInfo || !CurrentActorInfo->AvatarActor.IsValid())
    {
        return false;
    }

    APawn* Pawn = Cast<APawn>(CurrentActorInfo->AvatarActor.Get());

    UWorld* World = GetWorld();
    if (!Pawn || !World)
    {
        return false;
    }

    FVector TraceStart;
    FRotator ViewRotation;
    Pawn->GetActorEyesViewPoint(TraceStart, ViewRotation);

    FVector AimDir = ViewRotation.Vector();
    if (const UFirearmComponent* FirearmComp = GetFirearmComponent())
    {
        const float SpreadDeg = GetCurrentSpreadDegrees(FirearmComp);
        if (SpreadDeg > 0.0f)
        {
            AimDir = FMath::VRandCone(AimDir, FMath::DegreesToRadians(SpreadDeg));
        }
    }
    const FVector TraceEnd = TraceStart + (AimDir * InWeaponRange);

    FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(WeaponFireTrace), true, Pawn);
    TraceParams.bReturnPhysicalMaterial = true;

    const bool bHit = World->LineTraceSingleByChannel(
        OutHitResult,
        TraceStart,
        TraceEnd,
        ECC_Visibility,
        TraceParams
    );

#if WITH_EDITOR
    UKismetSystemLibrary::DrawDebugLine(World, TraceStart, bHit ? OutHitResult.ImpactPoint : TraceEnd, FLinearColor::Red, 2.0f, 1.0f);
#endif

    return bHit;
}

void UGA_WeaponFire::ApplyDamageToTarget(const FHitResult& HitResult, float BaseDamage) const
{
    AActor* TargetActor = HitResult.GetActor();
    if (!TargetActor || !DamageEffectClass || !CurrentActorInfo)
    {
        return;
    }

    UAbilitySystemComponent* SourceASC = CurrentActorInfo->AbilitySystemComponent.Get();
    UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(TargetActor);;

    if (SourceASC && TargetASC)
    {
        AActor* Avatar = CurrentActorInfo->AvatarActor.Get();
        AActor* EffectCauser = GetEquippedItem() ? static_cast<AActor*>(GetEquippedItem()) : Avatar;

        FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
        EffectContext.AddInstigator(Avatar, EffectCauser);
        EffectContext.AddHitResult(HitResult);

        FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass, 1.0f, EffectContext);
        if (SpecHandle.IsValid())
        {
            const FGameplayTag DamageTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));
            SpecHandle.Data.Get()->SetSetByCallerMagnitude(DamageTag, BaseDamage);
            SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);
        }
    }
}

void UGA_WeaponFire::OnFireTick()
{
    UWorld* World = GetWorld();
    UFirearmComponent* FirearmComponent = GetFirearmComponent();
    if (!World || !FirearmComponent)
    {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
        return;
    }

    if (UAmmoComponent* AmmoComponent = GetWeaponAmmoComponent())
    {
        if (!AmmoComponent->TryConsumeAmmo(AmmoCost))
        {
            EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
            return;
        }
    }

    LastFireTime = World->GetTimeSeconds();

    ProcessHit(FirearmComponent);
    ApplyWeaponRecoil();

    if (FirearmComponent->CurrentFireMode == EFireMode::Burst)
    {
        HandleBurstLogic(FirearmComponent);
    }
}

ABaseEquipment* UGA_WeaponFire::GetEquippedItem() const
{
    if (!CurrentActorInfo || !CurrentActorInfo->AvatarActor.IsValid())
    {
        return nullptr;
    }

    AActor* Avatar = CurrentActorInfo->AvatarActor.Get();
    if (UEquipmentComponent* EquipComp = Avatar->FindComponentByClass<UEquipmentComponent>())
    {
        return EquipComp->GetCurrentItem();
    }

    return nullptr;
}

float UGA_WeaponFire::GetFireRate() const
{
    const UFirearmComponent* FirearmComp = GetFirearmComponent();
    const int32 SafeRPM = FirearmComp ? FMath::Max(1, FirearmComp->RoundsPerMinute) : 600;
    return 60.0f / static_cast<float>(SafeRPM);
}

bool UGA_WeaponFire::CanShotAfterLastFire(float FireRate) const
{
    const UWorld* World = GetWorld();
    if (!World)
    {
        return false;
    }

    return (World->GetTimeSeconds() - LastFireTime) >= FireRate;
}

void UGA_WeaponFire::SetAutoFireTimer(float FireRate)
{
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().SetTimer(
            FireTimerHandle,
            this,
            &UGA_WeaponFire::OnFireTick,
            FireRate,
            true
        );
    }
}

void UGA_WeaponFire::HandleBurstLogic(UFirearmComponent* FirearmComponent)
{
    CurrentBurstShotsFired++;
    if (CurrentBurstShotsFired >= FirearmComponent->ShotsPerBurst)
    {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
    }
}

void UGA_WeaponFire::ProcessHit(UFirearmComponent* FirearmComponent)
{
    FHitResult HitResult;
    if (PerformHitTrace(HitResult, FirearmComponent->WeaponRange))
    {
        if (HitResult.GetActor() && HasAuthority(&CurrentActivationInfo))
        {
            ApplyDamageToTarget(HitResult, FirearmComponent->BaseDamage);
        }
    }
}

void UGA_WeaponFire::ApplyWeaponRecoil() const
{
    if (!CurrentActorInfo || !CurrentActorInfo->IsLocallyControlledPlayer())
    {
        return;
    }

    ABaseEquipment* EquippedItem = GetEquippedItem();
    UWeaponRecoilComponent* WeaponRecoil = EquippedItem ? EquippedItem->FindComponentByClass<UWeaponRecoilComponent>() : nullptr;
    if (!WeaponRecoil)
    {
        return;
    }

    const APlayerController* PC = CurrentActorInfo->PlayerController.Get();
    const ACoop_PlayerCameraManager* CamManager = Cast<ACoop_PlayerCameraManager>(PC->PlayerCameraManager);
    URecoilCameraModifier* RecoilModifier = CamManager ? CamManager->GetRecoilModifier() : nullptr;
    if (!RecoilModifier)
    {
        return;
    }

    AActor* ViewTarget = PC->GetViewTarget() ? PC->GetViewTarget() : CurrentActorInfo->AvatarActor.Get();
    const FWeaponRecoilKick Kick = WeaponRecoil->ConsumeNextRecoilKick(IsAiming());
    RecoilModifier->AddRecoil(ViewTarget, Kick.Pitch, Kick.Yaw, Kick.KickInterpSpeed, Kick.RecoverySpeed);
}

bool UGA_WeaponFire::IsAiming() const
{
    if (const UAbilitySystemComponent* ASC = CurrentActorInfo ? CurrentActorInfo->AbilitySystemComponent.Get() : nullptr)
    {
        static const FGameplayTag AimingTag = FGameplayTag::RequestGameplayTag(FName("State.Weapon.Aiming"), false);
        return AimingTag.IsValid() && ASC->HasMatchingGameplayTag(AimingTag);
    }

    return false;
}

float UGA_WeaponFire::GetCurrentSpreadDegrees(const UFirearmComponent* FirearmComp) const
{
    if (!FirearmComp)
    {
        return 0.0f;
    }

    float Spread = FirearmComp->BaseSpreadDegrees;
    if (IsAiming())
    {
        if (const ABaseEquipment* EquippedItem = GetEquippedItem())
        {
            if (const UWeaponADSComponent* ADSComp = EquippedItem->FindComponentByClass<UWeaponADSComponent>())
            {
                Spread *= ADSComp->ADSSpreadMultiplier;
            }
        }
    }

    return Spread;
}
