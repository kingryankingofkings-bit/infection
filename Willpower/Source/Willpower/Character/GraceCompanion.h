// Grace — AI companion, NEVER playable, NEVER possessable. NEW OUTPUT (Batch 1). MODIFIED (Batch 2): vitality states.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GraceCompanion.generated.h"

class AWillCharacter;

/**
 * Grace's physical condition on the road (Batch 2, SYS-B2-03). Drives follow
 * speed, stride falter, and stop-response latency. Scripted-only transitions:
 * scene rows / sequence event tracks call SetVitality; no gameplay system may
 * improve it (ADL-021: her C05 collapse is canon, not a resource fail state).
 */
UENUM(BlueprintType)
enum class EGraceVitality : uint8
{
	Normal,		// Batch 1 default — all C01/C02 behavior unchanged
	Tired,		// road fatigue (C04 camps)
	Declining,	// C05 dehydration arc
	Critical,	// C05 collapse -> C06 cot (carried/laid only; no self-locomotion)
	Recovering	// C06 shop onward (fluids in; slow walk, "I can walk" three-step rule)
};

/**
 * Grace Power (6). Follow/carried companion for Chapter 1 escape beats.
 * IMMUTABLE RULE enforcement: this class refuses player possession outright
 * (execution mandate 3.1A / 6). Her stuffed tiger is a child component with
 * bDropAllowed=false — presence is asserted by test T-C01-013 in every scene
 * she occupies (Object_Continuity_Ledger OBJ_TIGER).
 */
UCLASS()
class WILLPOWER_API AGraceCompanion : public ACharacter
{
	GENERATED_BODY()

public:
	AGraceCompanion();

	virtual void PossessedBy(AController* NewController) override;

	void AttachCarried(AWillCharacter* Will);
	void DetachCarried();

	UFUNCTION(BlueprintPure, Category="Willpower|Grace")
	bool IsCarried() const { return bCarried; }

	/** True from BEAT-C01-0250 (never clears; validated). */
	UFUNCTION(BlueprintPure, Category="Willpower|Grace")
	bool HasTiger() const { return bHasTiger; }

	UFUNCTION(BlueprintCallable, Category="Willpower|Grace")
	void GiveTiger();

	/** Scripted-only: the two canonical separations (pillow before 0250; knocked loose 0300-0310). */
	UFUNCTION(BlueprintCallable, Category="Willpower|Grace")
	void ScriptedTigerTransfer(bool bToGrace);

	/** Scripted-only vitality transitions (Batch 2). Persisted in save schema v2; absent field loads as Normal. */
	UFUNCTION(BlueprintCallable, Category="Willpower|Grace")
	void SetVitality(EGraceVitality NewVitality);

	UFUNCTION(BlueprintPure, Category="Willpower|Grace")
	EGraceVitality GetVitality() const { return Vitality; }

private:
	bool bCarried = false;
	bool bHasTiger = false;
	EGraceVitality Vitality = EGraceVitality::Normal;
};
