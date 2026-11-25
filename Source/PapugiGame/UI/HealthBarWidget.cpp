// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HealthBarWidget.h"
#include "Components/Health/HealthComponent.h"
#include "GameFramework/Pawn.h"

void UHealthBarWidget::NativeConstruct()
{
	SetVisibility(ESlateVisibility::Collapsed);

	Super::NativeConstruct();
}

void UHealthBarWidget::BindToPawn(APawn* NewPawn)
{
	if (UHealthComponent* HealthComp = NewPawn->FindComponentByClass<UHealthComponent>())
	{
		HealthComp->OnHealthChangedDelegate.RemoveDynamic(this, &UHealthBarWidget::HandleHealthChanged);
		HealthComp->OnHealthChangedDelegate.AddDynamic(this, &UHealthBarWidget::HandleHealthChanged);

		SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		HandleHealthChanged(HealthComp->GetCurrentHealth(), HealthComp->GetMaxHealth());
	}
	else
	{
		SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UHealthBarWidget::UnbindFromPawn(APawn* OldPawn)
{
	if (UHealthComponent* HealthComp = OldPawn->FindComponentByClass<UHealthComponent>())
	{
		HealthComp->OnHealthChangedDelegate.RemoveDynamic(this, &UHealthBarWidget::HandleHealthChanged);
	}

	SetVisibility(ESlateVisibility::Collapsed);
}

void UHealthBarWidget::HandleHealthChanged(float CurrentHealth, float MaxHealth)
{
	const float Percent = (MaxHealth > 0.0f) ? FMath::Clamp(CurrentHealth / MaxHealth, 0.0f, 1.0f) : 0.0f;
	OnHealthUpdated(CurrentHealth, MaxHealth, Percent);
}