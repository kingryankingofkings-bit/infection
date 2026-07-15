// Canon-event flag authority. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "WillCanonStateSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCanonFlagChanged, FName, Flag, bool, bValue);

/**
 * Single source of truth for canon-event flags (CE_*) and world flags.
 * Nothing else in the game stores canon state. All writes route through
 * SetFlag so invariants (e.g. Syndicate-knowledge timing, canonauthority.md
 * section 3.3.10) are enforceable in one place and every change is logged
 * for the canon audit.
 */
UCLASS()
class WILLPOWER_API UWillCanonStateSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Willpower|Canon")
	void SetFlag(FName Flag, bool bValue);

	UFUNCTION(BlueprintPure, Category="Willpower|Canon")
	bool HasFlag(FName Flag) const;

	UFUNCTION(BlueprintPure, Category="Willpower|Canon")
	bool HasAllFlags(const TArray<FName>& Flags) const;

	/** Bulk restore from save. Bypasses invariants intentionally (saved state was already validated when written). */
	void RestoreFlags(const TSet<FName>& InFlags);
	const TSet<FName>& GetAllFlags() const { return ActiveFlags; }

	UPROPERTY(BlueprintAssignable, Category="Willpower|Canon")
	FOnCanonFlagChanged OnCanonFlagChanged;

private:
	/** Returns false (and logs a release-blocking error) if setting Flag now violates a canon invariant. */
	bool ValidateInvariant(FName Flag, bool bValue) const;

	TSet<FName> ActiveFlags;
};
