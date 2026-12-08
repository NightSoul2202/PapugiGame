// Fill out your copyright notice in the Description page of Project Settings.


#include "Equipment/Components/MeleeComponent.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"

UMeleeComponent::UMeleeComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UMeleeComponent::GetTraceSocketLocations(FVector& OutStart, FVector& OutEnd) const
{
	const USkeletalMeshComponent* TraceMesh = ResolveTraceMesh();
	if (!TraceMesh)
	{
		return false;
	}

	if (!TraceMesh->DoesSocketExist(TraceStartSocket) || !TraceMesh->DoesSocketExist(TraceEndSocket))
	{
		return false;
	}

	OutStart = TraceMesh->GetSocketLocation(TraceStartSocket);
	OutEnd = TraceMesh->GetSocketLocation(TraceEndSocket);

	return true;
}

USkeletalMeshComponent* UMeleeComponent::ResolveTraceMesh() const
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor)
	{
		return nullptr;
	}

	if (const ACharacter* CharacterOwner = Cast<ACharacter>(OwnerActor))
	{
		return CharacterOwner->GetMesh();
	}

	return OwnerActor->FindComponentByClass<USkeletalMeshComponent>();
}

