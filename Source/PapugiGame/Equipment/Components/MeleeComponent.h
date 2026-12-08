// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MeleeComponent.generated.h"

class UAnimMontage;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PAPUGIGAME_API UMeleeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UMeleeComponent();

	bool GetTraceSocketLocations(FVector& OutStart, FVector& OutEnd) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Melee Stats")
	float BaseDamage = 25.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Melee Stats")
	float TraceDistance = 150.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Melee Stats")
	float TraceRadius = 30.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Melee Stats", meta = (ClampMin = "2", ClampMax = "8"))
	int32 TraceSubsteps = 3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Melee Trace")
	FName TraceStartSocket = FName("MeleeTraceStart");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Melee Trace")
	FName TraceEndSocket = FName("MeleeTraceEnd");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Melee Stats")
	UAnimMontage* MeleeAttackMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Coop|Melee Debug")
	bool bDrawDebugTrace = true;

private:
	USkeletalMeshComponent* ResolveTraceMesh() const;

		
};
