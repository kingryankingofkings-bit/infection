// Mutation-as-condition state machine. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Core/WillTypes.h"
#include "WillMutationComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMutationStateChanged, EWillMutationState, OldState, EWillMutationState, NewState);

/**
 * Mutation is a progressing CONDITION driven by canon-event flags — never a
 * skill tree (Mutation_State_Ledger.md). Batch 1 scope: Human ->
 * Infected_Stage1 -> Infected_Stage2 -> Immortal_Onset, each applying
 * movement/input degradation on AWillCharacter. Batch 2 appends
 * Immortal_Active (C02) -> Sensation_Loss_1 (C04) -> Behemoth_Expressed (C06);
 * these change feel/FX and combat capability, never input authority.
 * Pain is never suppressed: every transition fires OnMutationStateChanged,
 * which Blueprint binds to pain feedback (post-process, audio, haptics) per
 * canonauthority.md 3.3.6. Progression stays forward-only through C06.
 */
UCLASS(ClassGroup=(Willpower), meta=(BlueprintSpawnableComponent))
class WILLPOWER_API UWillMutationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	/** Only scripted story logic (scene rows, cutscene event tracks) calls this. Transitions are forward-only in C01. */
	UFUNCTION(BlueprintCallable, Category="Willpower|Mutation")
	void AdvanceTo(EWillMutationState NewState);

	UFUNCTION(BlueprintPure, Category="Willpower|Mutation")
	EWillMutationState GetState() const { return State; }

	/** Movement-speed multiplier for the current infection stage (consumed by AWillCharacter). */
	UFUNCTION(BlueprintPure, Category="Willpower|Mutation")
	float GetMoveSpeedMultiplier() const;

	/** Camera/input "weight" 0..1 for degradation FX (0 = clean). */
	UFUNCTION(BlueprintPure, Category="Willpower|Mutation")
	float GetInputDegradation() const;

	UPROPERTY(BlueprintAssignable, Category="Willpower|Mutation")
	FOnMutationStateChanged OnMutationStateChanged;

	void RestoreState(EWillMutationState Saved) { State = Saved; }

private:
	EWillMutationState State = EWillMutationState::Human;
};
