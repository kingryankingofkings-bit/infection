// NEW OUTPUT (Batch 1).
#include "Core/WillPlayerController.h"
#include "Character/WillCharacter.h"
#include "Willpower.h"
#include "GameFramework/SpectatorPawn.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"

void AWillPlayerController::BeginPlay()
{
	Super::BeginPlay();
	SetWillInputMode(EWillInputMode::Menu);
}

void AWillPlayerController::OnPossess(APawn* InPawn)
{
	// IMMUTABLE RULE: Will Power is the sole playable character (execution
	// mandate 3.1A). Possessing anything else is a release-blocking defect.
	if (InPawn && !InPawn->IsA<AWillCharacter>() && !InPawn->IsA<ASpectatorPawn>())
	{
		UE_LOG(LogWillpower, Error,
			TEXT("RELEASE-BLOCKING: attempted possession of non-Will pawn '%s'. Refused."),
			*InPawn->GetName());
		return; // refuse possession entirely
	}
	Super::OnPossess(InPawn);
	if (InPawn && InPawn->IsA<AWillCharacter>())
	{
		SetWillInputMode(EWillInputMode::Gameplay);
	}
}

void AWillPlayerController::SetWillInputMode(EWillInputMode Mode)
{
	CurrentMode = Mode;
	ClearAllContexts();

	UEnhancedInputLocalPlayerSubsystem* Input =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!Input)
	{
		UE_LOG(LogWillpower, Warning, TEXT("Input: EnhancedInput subsystem unavailable"));
		return;
	}

	switch (Mode)
	{
	case EWillInputMode::Menu:
		if (MenuContext) { Input->AddMappingContext(MenuContext, /*Priority*/ 10); }
		SetInputMode(FInputModeUIOnly());
		SetShowMouseCursor(true);
		break;
	case EWillInputMode::Gameplay:
		if (GameplayContext) { Input->AddMappingContext(GameplayContext, 0); }
		SetInputMode(FInputModeGameOnly());
		SetShowMouseCursor(false);
		break;
	case EWillInputMode::CutsceneLocked:
		if (CutsceneContext) { Input->AddMappingContext(CutsceneContext, 20); } // skip-hold only
		SetInputMode(FInputModeGameOnly());
		SetShowMouseCursor(false);
		break;
	}
	UE_LOG(LogWillpower, Verbose, TEXT("Input: mode -> %d"), static_cast<int32>(Mode));
}

void AWillPlayerController::ClearAllContexts()
{
	if (UEnhancedInputLocalPlayerSubsystem* Input =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (GameplayContext) { Input->RemoveMappingContext(GameplayContext); }
		if (MenuContext)     { Input->RemoveMappingContext(MenuContext); }
		if (CutsceneContext) { Input->RemoveMappingContext(CutsceneContext); }
	}
}
