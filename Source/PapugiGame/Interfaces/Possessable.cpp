// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/Possessable.h"

UInputMappingContext* IPossessable::GetPossessInputMapping() const
{
	return nullptr;
}

FGameplayTag IPossessable::GetHUDModeTag() const
{
	return FGameplayTag();
}

bool IPossessable::CanPossessed() const
{
	return true;
}
