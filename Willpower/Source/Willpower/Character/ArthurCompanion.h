// Arthur Hawks — AI companion, NEVER playable, NEVER possessable. NEW OUTPUT (Batch 2).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ArthurCompanion.generated.h"

/** Arthur's guarded travel posture relative to Will and Grace (BEAT-C04-0220: never ahead, never inside arm's reach). */
UENUM(BlueprintType)
enum class EArthurStance : uint8
{
	GuardedFollow,	// C04 default: Grace's far side, blade-side clear of Will's reach
	BetweenWillAndGrace,	// camp/night stance (BEAT-C04-0300 pact)
	Detached		// off-party beats (C05 run to New Ogden; rejoins at the shop, BEAT-C06-0120)
};

/**
 * Arthur Hawks (former physician, Flagstaff Station researcher). Joins the
 * party in C04 and remains through the batch (C05 separation, C06 shop rejoin).
 * IMMUTABLE RULE enforcement mirrors AGraceCompanion: this class refuses
 * player possession outright (execution mandate 3.1A / 6). The kukri is a
 * child component that never leaves him in Batch 2 scope
 * (Object_Continuity_Ledger OBJ_ARTHUR_KUKRI).
 * Carries tag Willpower.Combat.Protected: structurally unstrikeable by Will.
 */
UCLASS()
class WILLPOWER_API AArthurCompanion : public ACharacter
{
	GENERATED_BODY()

public:
	AArthurCompanion();

	virtual void PossessedBy(AController* NewController) override;

	UFUNCTION(BlueprintCallable, Category="Willpower|Arthur")
	void SetStance(EArthurStance NewStance);

	UFUNCTION(BlueprintPure, Category="Willpower|Arthur")
	EArthurStance GetStance() const { return Stance; }

	/** True while Arthur travels apart from the party (C05 gate run -> C06 shop). Drives spawn/despawn per scene row. */
	UFUNCTION(BlueprintPure, Category="Willpower|Arthur")
	bool IsDetached() const { return Stance == EArthurStance::Detached; }

private:
	EArthurStance Stance = EArthurStance::GuardedFollow;
};
