// NEW OUTPUT (Batch 1).
#include "Character/WillCharacter.h"
#include "Character/WillMutationComponent.h"
#include "Character/GraceCompanion.h"
#include "Interaction/WillInteractionComponent.h"
#include "Willpower.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"

AWillCharacter::AWillCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(38.f, 96.f); // 6'2" build at UE 1uu=1cm scale

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 380.f;
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->SocketOffset = FVector(0.f, 55.f, 55.f); // over-shoulder framing

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	Mutation = CreateDefaultSubobject<UWillMutationComponent>(TEXT("Mutation"));
	Interaction = CreateDefaultSubobject<UWillInteractionComponent>(TEXT("Interaction"));

	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->JumpZVelocity = 0.f; // no jump in C01 (no manuscript action requires it; see input spec)
}

void AWillCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EIC)
	{
		UE_LOG(LogWillpower, Error, TEXT("WillCharacter: EnhancedInputComponent missing (check DefaultInput.ini classes)"));
		return;
	}
	if (IA_Move)     { EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AWillCharacter::HandleMove); }
	if (IA_Look)     { EIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AWillCharacter::HandleLook); }
	if (IA_Sprint)   { EIC->BindAction(IA_Sprint, ETriggerEvent::Started, this, &AWillCharacter::HandleSprintStart);
	                   EIC->BindAction(IA_Sprint, ETriggerEvent::Completed, this, &AWillCharacter::HandleSprintEnd); }
	if (IA_Interact) { EIC->BindAction(IA_Interact, ETriggerEvent::Started, this, &AWillCharacter::HandleInteract); }
	if (IA_Pause)    { EIC->BindAction(IA_Pause, ETriggerEvent::Started, this, &AWillCharacter::HandlePause); }
}

void AWillCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	RefreshMoveSpeed();
}

void AWillCharacter::HandleMove(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (Controller && !Axis.IsNearlyZero())
	{
		const FRotator YawRot(0.f, Controller->GetControlRotation().Yaw, 0.f);
		AddMovementInput(FRotationMatrix(YawRot).GetUnitAxis(EAxis::X), static_cast<float>(Axis.Y));
		AddMovementInput(FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y), static_cast<float>(Axis.X));
	}
}

void AWillCharacter::HandleLook(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	// Infection degradation makes the camera "heavier" (ADL-007) — scaled, never zeroed.
	const float Weight = Mutation ? (1.f - 0.5f * Mutation->GetInputDegradation()) : 1.f;
	AddControllerYawInput(static_cast<float>(Axis.X) * Weight);
	AddControllerPitchInput(static_cast<float>(Axis.Y) * Weight);
}

void AWillCharacter::HandleSprintStart(const FInputActionValue& /*Value*/)
{
	bSprinting = true;
}

void AWillCharacter::HandleSprintEnd(const FInputActionValue& /*Value*/)
{
	bSprinting = false;
}

void AWillCharacter::HandleInteract(const FInputActionValue& /*Value*/)
{
	if (IsCarryingGrace())
	{
		return; // both hands full: one around Grace, tiger pressed between (SRC-C01-P0165)
	}
	if (Interaction)
	{
		Interaction->TryInteract();
	}
}

void AWillCharacter::HandlePause(const FInputActionValue& /*Value*/)
{
	// Pause menu handled at UI layer; character just requests it.
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		// BP_WillCharacter binds a UI event to this log hook via delegate if needed;
		// default path: UI_PauseMenu listens for IA_Pause through its own binding.
		UE_LOG(LogWillpower, Verbose, TEXT("Pause requested"));
		UGameplayStatics::SetGamePaused(PC, true);
	}
}

void AWillCharacter::SetCarryingGrace(AGraceCompanion* Grace, bool bCarry)
{
	if (bCarry && Grace)
	{
		CarriedGrace = Grace;
		Grace->AttachCarried(this);
	}
	else if (CarriedGrace)
	{
		CarriedGrace->DetachCarried();
		CarriedGrace = nullptr;
	}
	RefreshMoveSpeed();
}

void AWillCharacter::RefreshMoveSpeed()
{
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		const float Mult = Mutation ? Mutation->GetMoveSpeedMultiplier() : 1.f;
		const float Base = bSprinting ? SprintSpeed : WalkSpeed;
		Move->MaxWalkSpeed = Base * Mult;
	}
}
