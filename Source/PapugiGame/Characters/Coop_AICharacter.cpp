// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Coop_AICharacter.h"
#include "Characters/EnemyDataAsset.h"
#include "Controllers/Coop_AIController.h"
#include "GAS/Attributes/HealthAttributeSet.h"
#include "GAS/Attributes/MovementAttributeSet.h"
#include "AbilitySystemComponent.h"
#include "Equipment/Core/BaseEquipment.h"
#include "Components/Equipment/EquipmentComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "AIController.h"
#include "BrainComponent.h"

ACoop_AICharacter::ACoop_AICharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Team = ETeam::Enemies;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	SetNetUpdateFrequency(30.0f);
	SetMinNetUpdateFrequency(5.0f);

	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	HealthAttributeSet = CreateDefaultSubobject<UHealthAttributeSet>(TEXT("HealthAttributeSet"));
	MovementAttributeSet = CreateDefaultSubobject<UMovementAttributeSet>(TEXT("MovementAttributeSet"));

	EquipmentComponent = CreateDefaultSubobject<UEquipmentComponent>(TEXT("EquipmentComponent"));

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->DefaultLandMovementMode = MOVE_NavWalking;
		MoveComp->bEnablePhysicsInteraction = false;
		MoveComp->bUseControllerDesiredRotation = true;
	}

	if (USkeletalMeshComponent* MeshComp = GetMesh())
	{
		MeshComp->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickMontagesWhenNotRendered;
	}

	bUseControllerRotationYaw = false;
}

UBehaviorTree* ACoop_AICharacter::GetBehaviorTree() const
{
	return EnemyData ? EnemyData->BehaviorTree.Get() : nullptr;
}

void ACoop_AICharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);

		InitializeCharacterComponents(AbilitySystemComponent);
	}

	if (HasAuthority())
	{
		InitializeAIStatsAndAbilities();
	}
}

void ACoop_AICharacter::InitializeAIStatsAndAbilities()
{
	if (!EnemyData || !AbilitySystemComponent)
	{
		return;
	}

	ApplyStartupEffect(EnemyData->BaseStatsEffect);

	for (const TSubclassOf<UGameplayEffect>& EffectClass : EnemyData->StartupEffects)
	{
		ApplyStartupEffect(EffectClass);
	}

	for (const TSubclassOf<UGameplayAbility>& AbilityClass : EnemyData->StartupAbilities)
	{
		if (AbilityClass)
		{
			AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(AbilityClass, 1, INDEX_NONE, this));
		}
	}

	if (EquipmentComponent && EnemyData->StartingWeapon)
	{
		const FTransform SpawnTransform = GetActorTransform();
		ABaseEquipment* SpawnedWeapon = GetWorld()->SpawnActorDeferred<ABaseEquipment>(
			EnemyData->StartingWeapon,
			SpawnTransform,
			this,
			this,
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn
		);

		if (SpawnedWeapon)
		{
			SpawnedWeapon->FinishSpawning(SpawnTransform);
			EquipmentComponent->EquipItem(SpawnedWeapon);
		}
	}
}

void ACoop_AICharacter::ApplyStartupEffect(TSubclassOf<UGameplayEffect> EffectClass)
{
	if (!EffectClass || !AbilitySystemComponent)
	{
		return;
	}

	FGameplayEffectContextHandle Context = AbilitySystemComponent->MakeEffectContext();
	Context.AddInstigator(this, this);

	FGameplayEffectSpecHandle Spec = AbilitySystemComponent->MakeOutgoingSpec(EffectClass, 1.0f, Context);
	if (Spec.IsValid())
	{
		AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}
}

void ACoop_AICharacter::OnDeathStarted()
{
	Super::OnDeathStarted();

	if (HasAuthority())
	{
		if (AAIController* AICon = Cast<AAIController>(GetController()))
		{
			if (UBrainComponent* Brain = AICon->GetBrainComponent())
			{
				Brain->StopLogic(TEXT("Dead"));
			}
		}

		if (EquipmentComponent) 
		{
			EquipmentComponent->DropItem();
		}

		DetachFromControllerPendingDestroy();

		SetReplicateMovement(false);
		SetNetUpdateFrequency(2.0f);

		const float LifeSpan = EnemyData ? EnemyData->CorpseLifeSpan : 6.0f;
		SetLifeSpan(LifeSpan);
	}
}

UAbilitySystemComponent* ACoop_AICharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

const UEnemyDataAsset* ACoop_AICharacter::GetEnemyData() const
{
	return EnemyData;
}



