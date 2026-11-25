// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Movement/BaseMovementComponent.h"
#include "GAS/Attributes/MovementAttributeSet.h"
#include "AbilitySystemComponent.h"

void UBaseMovementComponent::InitializeMovementComponent(UAbilitySystemComponent* ASC)
{
	if (!ASC)
	{
		return;
	}

	FGameplayAttribute GA = UMovementAttributeSet::GetMoveSpeedAttribute();

	FOnGameplayAttributeValueChange& MoveSpeedDelegate = ASC->GetGameplayAttributeValueChangeDelegate(GA);
	MoveSpeedDelegate.RemoveAll(this);
	MoveSpeedDelegate.AddUObject(this, &UBaseMovementComponent::OnMoveSpeedChanged);

	if (ASC->HasAttributeSetForAttribute(GA))
	{
		MaxWalkSpeed = ASC->GetNumericAttribute(GA);
	}
}

void UBaseMovementComponent::OnMoveSpeedChanged(const FOnAttributeChangeData& Data)
{
	MaxWalkSpeed = Data.NewValue;
}
