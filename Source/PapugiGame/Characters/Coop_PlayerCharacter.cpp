// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/Coop_PlayerCharacter.h"
#include "Components/Movement/Coop_CharacterMovementComponent.h"
#include "Components/Equipment/EquipmentComponent.h"
#include "Components/Health/HealthComponent.h"
#include "Components/Interaction/InteractionComponent.h"
#include "Components/ClassSystem/HeroClassComponent.h"
#include "Core/Coop_PlayerState.h"
#include "Input/InputConfig.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbility.h"

ACoop_PlayerCharacter::ACoop_PlayerCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UCoop_CharacterMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	Team = ETeam::Players;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(RootComponent);
	CameraComponent->bUsePawnControlRotation = true;

	EquipmentComponent = CreateDefaultSubobject<UEquipmentComponent>(TEXT("EquipmentComponent"));
	HeroClassComponent = CreateDefaultSubobject<UHeroClassComponent>(TEXT("HeroClassComponent"));

	GetMovementComponent()->GetNavAgentPropertiesRef().bCanCrouch = true;
}

UAbilitySystemComponent* ACoop_PlayerCharacter::GetAbilitySystemComponent() const
{
	if (ACoop_PlayerState* PS = GetPlayerState<ACoop_PlayerState>())
	{
		return PS->GetAbilitySystemComponent();
	}

	return nullptr;
}

void ACoop_PlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (UCoop_CharacterMovementComponent* CharMovement = Cast<UCoop_CharacterMovementComponent>(GetCharacterMovement()))
	{
		CharMovement->OnSlideExitedDelegate.AddUObject(this, &ACoop_PlayerCharacter::StopSliding);
	}
}

void ACoop_PlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	InitAbilitySystemAndComponents();

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (HasAuthority() && ASC && !bHasInitializedClassAndAbilities)
	{
		bHasInitializedClassAndAbilities = true;

		if (HeroClassComponent)
		{
			HeroClassComponent->InitializeClass();
		}

		if (SprintAbilityClass && !SprintAbilityHandle.IsValid())
		{
			SprintAbilityHandle = ASC->GiveAbility(FGameplayAbilitySpec(SprintAbilityClass, 1, INDEX_NONE, this));
		}

		if (SlideAbilityClass && !SlideAbilityHandle.IsValid())
		{
			SlideAbilityHandle = ASC->GiveAbility(FGameplayAbilitySpec(SlideAbilityClass, 1, INDEX_NONE, this));
		}
	}
}

void ACoop_PlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	InitAbilitySystemAndComponents();
}

void ACoop_PlayerCharacter::OnRep_Controller()
{
	Super::OnRep_Controller();

	InitAbilitySystemAndComponents();
}

void ACoop_PlayerCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();

	InitAbilitySystemAndComponents();
}

FVector ACoop_PlayerCharacter::GetPawnViewLocation() const
{
	return CameraComponent ? CameraComponent->GetComponentLocation() : Super::GetPawnViewLocation();
}

void ACoop_PlayerCharacter::OnDeathStarted()
{
	Super::OnDeathStarted();

	if (IsLocallyControlled())
	{
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			DisableInput(PC);
		}
	}

	if (HasAuthority())
	{
		Drop();
	}
}

UInputMappingContext* ACoop_PlayerCharacter::GetPossessInputMapping() const
{
	return DefaultInputContext;
}

bool ACoop_PlayerCharacter::CanPossessed() const
{
	return !bIsDead;
}

void ACoop_PlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)     EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACoop_PlayerCharacter::Move);
		if (LookAction)     EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ACoop_PlayerCharacter::Look);
		if (JumpAction)     EIC->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
		if (SprintAction)
		{
			EIC->BindAction(SprintAction, ETriggerEvent::Triggered, this, &ACoop_PlayerCharacter::Sprint);
			EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &ACoop_PlayerCharacter::StopSprinting);
		}
		if (CrouchAction)
		{
			EIC->BindAction(CrouchAction, ETriggerEvent::Triggered, this, &ACoop_PlayerCharacter::StartCrouching);
			EIC->BindAction(CrouchAction, ETriggerEvent::Completed, this, &ACoop_PlayerCharacter::StopCrouching);
		}
		if (SlideAction)    EIC->BindAction(SlideAction, ETriggerEvent::Started, this, &ACoop_PlayerCharacter::Slide);
		if (InteractAction) EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &ACoop_PlayerCharacter::Interact);
		if (DropAction)     EIC->BindAction(DropAction, ETriggerEvent::Started, this, &ACoop_PlayerCharacter::Drop);

		if (InputConfig)
		{
			for (const FCoop_InputAction& Action : InputConfig->InputActions)
			{
				if (Action.InputAction && Action.InputTag.IsValid())
				{
					EIC->BindAction(Action.InputAction, ETriggerEvent::Started, this, &ACoop_PlayerCharacter::Input_AbilityInputTagPressed, Action.InputTag);
					EIC->BindAction(Action.InputAction, ETriggerEvent::Completed, this, &ACoop_PlayerCharacter::Input_AbilityInputTagReleased, Action.InputTag);
					EIC->BindAction(Action.InputAction, ETriggerEvent::Canceled, this, &ACoop_PlayerCharacter::Input_AbilityInputTagReleased, Action.InputTag);
				}
			}
		}
	}
}

void ACoop_PlayerCharacter::InitAbilitySystemAndComponents()
{
	ACoop_PlayerState* PS = GetPlayerState<ACoop_PlayerState>();
	if (!PS)
	{
		return;
	}

	UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
	if (!ASC)
	{
		return;
	}

	ASC->InitAbilityActorInfo(PS, this);
	InitializeCharacterComponents(ASC);
}

void ACoop_PlayerCharacter::StartCrouching()
{
	Super::Crouch(true);
}

void ACoop_PlayerCharacter::StopCrouching()
{
	Super::UnCrouch(true);
}

void ACoop_PlayerCharacter::Move(const FInputActionValue& InputValue)
{
	const FVector2D MoveVector = InputValue.Get<FVector2D>();

	if (Controller)
	{
		AddMovementInput(GetActorForwardVector(), MoveVector.Y);
		AddMovementInput(GetActorRightVector(), MoveVector.X);
	}
}

void ACoop_PlayerCharacter::Look(const FInputActionValue& InputValue)
{
	const FVector2D LookVector = InputValue.Get<FVector2D>();

	if (Controller)
	{
		AddControllerYawInput(LookVector.X);
		AddControllerPitchInput(LookVector.Y);
	}
}

void ACoop_PlayerCharacter::Sprint()
{
	ActivateAbilityByClass(SprintAbilityClass);
}

void ACoop_PlayerCharacter::StopSprinting()
{
	CancelAbilityByClass(SprintAbilityClass);
}

void ACoop_PlayerCharacter::Slide()
{
	ActivateAbilityByClass(SlideAbilityClass);
}

void ACoop_PlayerCharacter::StopSliding()
{
	CancelAbilityByClass(SlideAbilityClass);
}

void ACoop_PlayerCharacter::Interact()
{
	if (UInteractionComponent* InteractComp = FindComponentByClass<UInteractionComponent>())
	{
		InteractComp->TryInteract();
	}
}

void ACoop_PlayerCharacter::Drop()
{
	if (UEquipmentComponent* EquipComp = FindComponentByClass<UEquipmentComponent>())
	{
		EquipComp->DropItem();
	}
}

void ACoop_PlayerCharacter::Input_AbilityInputTagPressed(FGameplayTag InputTag)
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		for (FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
		{
			if (Spec.Ability && (Spec.DynamicAbilityTags.HasTagExact(InputTag) || Spec.Ability->AbilityTags.HasTagExact(InputTag)))
			{
				Spec.InputPressed = true;

				if (Spec.IsActive())
				{
					ASC->AbilitySpecInputPressed(Spec);

					TArray<UGameplayAbility*> Instances = Spec.GetAbilityInstances();
					const FPredictionKey ActivationKey = Instances.Num() > 0
						? Instances.Last()->GetCurrentActivationInfo().GetActivationPredictionKey()
						: FPredictionKey();

					ASC->InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, Spec.Handle, ActivationKey);
				}
				else
				{
					ASC->TryActivateAbility(Spec.Handle);
				}
			}
		}
	}
}

void ACoop_PlayerCharacter::Input_AbilityInputTagReleased(FGameplayTag InputTag)
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		for (FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
		{
			if (Spec.Ability && (Spec.DynamicAbilityTags.HasTagExact(InputTag) || Spec.Ability->AbilityTags.HasTagExact(InputTag)))
			{
				Spec.InputPressed = false;

				if (Spec.IsActive())
				{
					ASC->AbilitySpecInputReleased(Spec);

					TArray<UGameplayAbility*> Instances = Spec.GetAbilityInstances();
					const FPredictionKey ActivationKey = Instances.Num() > 0
						? Instances.Last()->GetCurrentActivationInfo().GetActivationPredictionKey()
						: FPredictionKey();

					ASC->InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, Spec.Handle, ActivationKey);
				}
			}
		}
	}
}

void ACoop_PlayerCharacter::ActivateAbilityByClass(TSubclassOf<class UGameplayAbility> AbilityClass)
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		if (AbilityClass)
		{
			ASC->TryActivateAbilityByClass(AbilityClass);
		}
	}
}

void ACoop_PlayerCharacter::CancelAbilityByClass(TSubclassOf<class UGameplayAbility> AbilityClass)
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		if (AbilityClass)
		{
			ASC->CancelAbility(AbilityClass.GetDefaultObject());
		}
	}
}


