// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Coop_CharacterBase.h"
#include "Components/Health/HealthComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "Net/UnrealNetwork.h"
#include "Components/Movement/BaseMovementComponent.h"


ACoop_CharacterBase::ACoop_CharacterBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UBaseMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = false;

	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}

void ACoop_CharacterBase::InitializeCharacterComponents(UAbilitySystemComponent* ASC)
{
	if (!ASC)
	{
		return;
	}

	if (HealthComponent)
	{
		HealthComponent->InitializeHealthComponent(ASC);
	}

	if (UBaseMovementComponent* MoveComp = Cast<UBaseMovementComponent>(GetCharacterMovement()))
	{
		MoveComp->InitializeMovementComponent(ASC);
	}
}

void ACoop_CharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ACoop_CharacterBase, Team);
	DOREPLIFETIME(ACoop_CharacterBase, bIsDead);
}

void ACoop_CharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (HealthComponent)
	{
		HealthComponent->OnCharacterDeathDelegate.AddDynamic(this, &ACoop_CharacterBase::HandleDeath);
	}
}

void ACoop_CharacterBase::HandleDeath()
{
	if (!HasAuthority() || bIsDead)
	{
		return;
	}

	bIsDead = true;

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->CancelAbilities();
	}
	
	OnRep_IsDead();
}

void ACoop_CharacterBase::OnRep_IsDead()
{
	if (!bIsDead)
	{
		return;
	}

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->AddLooseGameplayTag(FGameplayTag::RequestGameplayTag(FName("State.Death")));
	}

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->DisableMovement();
		MoveComp->StopMovementImmediately();
	}

	DisableCollision();
	EnableRagdoll();

	OnDeathStarted();
}

void ACoop_CharacterBase::DisableCollision()
{
	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Capsule->SetCollisionResponseToAllChannels(ECR_Ignore);
	}
}

void ACoop_CharacterBase::EnableRagdoll()
{
	if (USkeletalMeshComponent* MeshComp = GetMesh())
	{
		MeshComp->SetCollisionProfileName(TEXT("Ragdoll"));
		MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		MeshComp->SetSimulatePhysics(true);
	}
}

void ACoop_CharacterBase::OnDeathStarted()
{
}

bool ACoop_CharacterBase::IsDead() const
{
	return bIsDead;
}

UAbilitySystemComponent* ACoop_CharacterBase::GetAbilitySystemComponent() const
{
	return nullptr;
}

FGenericTeamId ACoop_CharacterBase::GetGenericTeamId() const
{
	return TeamUtils::ToGenericTeamId(Team);
}

void ACoop_CharacterBase::SetGenericTeamId(const FGenericTeamId& NewTeamId)
{
	if (HasAuthority())
	{
		Team = TeamUtils::FromGenericTeamId(NewTeamId);
	}
}

