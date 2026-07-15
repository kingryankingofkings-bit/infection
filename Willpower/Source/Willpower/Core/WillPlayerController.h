// Player controller: input modes + cutscene lock. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Core/WillTypes.h"
#include "WillPlayerController.generated.h"

class UInputMappingContext;

/**
 * The only controller in the game, and it only ever possesses Will's pawn or
 * nothing. Enforces the Will-only rule at the framework level: OnPossess
 * rejects any pawn that is not AWillCharacter (release-blocking log + eject).
 */
UCLASS()
class WILLPOWER_API AWillPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	/** Applies mapping contexts + UI input mode for the requested state. */
	UFUNCTION(BlueprintCallable, Category="Willpower|Input")
	void SetWillInputMode(EWillInputMode Mode);

	UFUNCTION(BlueprintPure, Category="Willpower|Input")
	EWillInputMode GetWillInputMode() const { return CurrentMode; }

	// Assigned in BP_WillPlayerController (soft-safe: null-checked on use).
	UPROPERTY(EditDefaultsOnly, Category="Willpower|Input")
	TObjectPtr<UInputMappingContext> GameplayContext;

	UPROPERTY(EditDefaultsOnly, Category="Willpower|Input")
	TObjectPtr<UInputMappingContext> MenuContext;

	/** Cutscene context maps ONLY the hold-to-skip action. */
	UPROPERTY(EditDefaultsOnly, Category="Willpower|Input")
	TObjectPtr<UInputMappingContext> CutsceneContext;

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void BeginPlay() override;

private:
	void ClearAllContexts();
	EWillInputMode CurrentMode = EWillInputMode::Menu;
};
