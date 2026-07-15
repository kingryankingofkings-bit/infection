// Interaction detection/focus. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WillInteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnFocusChanged, AActor*, NewFocus, const FText&, Prompt);

/**
 * Sphere-overlap + view-cone focus selection for IWillInteractable actors.
 * Owned by AWillCharacter. UI binds OnFocusChanged for the prompt widget.
 */
UCLASS(ClassGroup=(Willpower), meta=(BlueprintSpawnableComponent))
class WILLPOWER_API UWillInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWillInteractionComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Bound to IA_Interact. Returns true if an interaction fired. */
	UFUNCTION(BlueprintCallable, Category="Willpower|Interaction")
	bool TryInteract();

	UFUNCTION(BlueprintPure, Category="Willpower|Interaction")
	AActor* GetFocusedActor() const { return Focused.Get(); }

	UPROPERTY(EditAnywhere, Category="Willpower|Interaction", meta=(ClampMin="50.0"))
	float InteractRadius = 220.f;

	/** Dot-product threshold against camera forward (0.5 = ~60 degree cone). */
	UPROPERTY(EditAnywhere, Category="Willpower|Interaction", meta=(ClampMin="-1.0", ClampMax="1.0"))
	float ViewConeDot = 0.5f;

	UPROPERTY(BlueprintAssignable, Category="Willpower|Interaction")
	FOnFocusChanged OnFocusChanged;

private:
	void UpdateFocus();
	TWeakObjectPtr<AActor> Focused;
};
