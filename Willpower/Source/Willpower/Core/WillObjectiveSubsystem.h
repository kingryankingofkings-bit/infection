// Objective + narrative timer channel. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "WillObjectiveSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnObjectiveChanged, FName, ObjectiveId, FText, DisplayText);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInfectionTimerTick, float, RemainingSeconds);

/**
 * Linear objective display (one active objective; this is a linear story game,
 * not a quest log) plus the Chapter 1 diegetic infection countdown channel.
 * The timer is NARRATIVE UI ONLY: no gameplay failure binds to it; canonical
 * beats (54:12 / 48:33 / 44:51) are trigger-driven (see Canon_Conflict_Log
 * CCL-0001 and Adaptation_Decision_Log ADL-004).
 */
UCLASS()
class WILLPOWER_API UWillObjectiveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category="Willpower|Objective")
	void SetObjective(FName ObjectiveId, FText DisplayText);

	UFUNCTION(BlueprintCallable, Category="Willpower|Objective")
	void ClearObjective();

	UFUNCTION(BlueprintPure, Category="Willpower|Objective")
	FName GetActiveObjective() const { return ActiveObjectiveId; }

	// --- infection timer (C01) ---
	UFUNCTION(BlueprintCallable, Category="Willpower|Timer")
	void StartInfectionTimer(float StartSeconds /* 57*60 */);

	/** Cutscene event tracks pin the display to canonical values at beats. */
	UFUNCTION(BlueprintCallable, Category="Willpower|Timer")
	void PinInfectionTimer(float RemainingSeconds);

	UFUNCTION(BlueprintCallable, Category="Willpower|Timer")
	void StopInfectionTimer();

	UFUNCTION(BlueprintPure, Category="Willpower|Timer")
	bool IsInfectionTimerActive() const { return bTimerActive; }

	UFUNCTION(BlueprintPure, Category="Willpower|Timer")
	float GetInfectionRemainingSeconds() const { return RemainingSeconds; }

	UPROPERTY(BlueprintAssignable, Category="Willpower|Objective") FOnObjectiveChanged OnObjectiveChanged;
	UPROPERTY(BlueprintAssignable, Category="Willpower|Timer") FOnInfectionTimerTick OnInfectionTimerTick;

private:
	FName ActiveObjectiveId;
	bool bTimerActive = false;
	float RemainingSeconds = 0.f;
};
