#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Components/SkinnedMeshComponent.h"
#include "GA_MeleeAttack.generated.h"

class ABaseEquipment;
class UMeleeComponent;
class UGameplayEffect;

UCLASS()
class PAPUGIGAME_API UGA_MeleeAttack : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_MeleeAttack();

protected:
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const override;
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Melee")
	TSubclassOf<UGameplayEffect> MeleeEffectClass;

	UFUNCTION(BlueprintCallable, Category = "Coop|Melee")
	UMeleeComponent* GetMeleeComponent() const;

	UFUNCTION()
	void OnMontageCompleted();

	UFUNCTION()
	void OnMontageCancelled();

	UFUNCTION()
	void OnHitWindowBegin(FGameplayEventData EventData);

	UFUNCTION()
	void OnHitEventReceived(FGameplayEventData EventData);

	UFUNCTION()
	void OnHitWindowEnd(FGameplayEventData EventData);

	UFUNCTION()
	void OnComboWindowReceived(FGameplayEventData EventData);

	UFUNCTION()
	void OnComboWindowBegin(FGameplayEventData EventData);

	UFUNCTION()
	void OnComboWindowEnd(FGameplayEventData EventData);

	UFUNCTION()
	void OnComboInputPressed(float TimeWaited);

private:
	ABaseEquipment* GetEquippedItem() const;
	void StartWaitInputPressTask();
	void ProcessSocketTrace(APawn* Pawn, const UMeleeComponent* MeleeComp);
	void ExecuteSweepSegment(UWorld* World, APawn* Pawn, const UMeleeComponent* MeleeComp, const FVector& SegmentStart, const FVector& SegmentEnd);
	void ApplyDamageToHitTargets(APawn* Pawn, const UMeleeComponent* MeleeComp, const TArray<FHitResult>& HitResults);

	void EnableServerBoneRefresh(const FGameplayAbilityActorInfo* ActorInfo);
	void RestoreServerBoneRefresh(const FGameplayAbilityActorInfo* ActorInfo);

	TSet<TWeakObjectPtr<AActor>> HitTargets;

	FVector PrevTraceStart = FVector::ZeroVector;
	FVector PrevTraceEnd = FVector::ZeroVector;
	bool bHasPreviousTracePoints = false;

	int32 ComboIndex = 1;
	bool bComboSaved = false;
	bool bComboQueuedForCurrentSwing = false;

	bool bModifiedAnimTickOption = false;
	EVisibilityBasedAnimTickOption SavedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPose;

	FName GetCurrentMontageSection() const;
	void TryAdvanceCombo();

	FName LastComboProcessedSection = NAME_None;
	FName ActiveComboWindowSection = NAME_None;
};