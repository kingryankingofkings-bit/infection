// Interaction interface. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WillInteractable.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UWillInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Implemented by every interactable (tiger pickup, closet door, Tylenol chain,
 * ring-toss booth, coffee-table leg...). Focus selection and prompting are
 * handled by UWillInteractionComponent on the player character.
 */
class WILLPOWER_API IWillInteractable
{
	GENERATED_BODY()

public:
	/** Whether Will can currently interact (gates: canon flags, scene state). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Willpower|Interaction")
	bool CanInteract(AActor* Interactor) const;

	/** UI prompt text (localized). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Willpower|Interaction")
	FText GetPromptText() const;

	/** Perform the interaction. Canon-significant interactables set flags via UWillCanonStateSubsystem. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Willpower|Interaction")
	void Interact(AActor* Interactor);
};
