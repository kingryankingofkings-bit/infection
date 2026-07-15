// Melee combat for Will — bare-hand fight rhythm. NEW OUTPUT (Batch 2).
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Core/WillTypes.h"
#include "WillCombatComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCombatTargetKilled, AActor*, Target);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFinisherRequested, AActor*, Target);

/** Strike types exposed to Enhanced Input (IA_Attack / IA_AltAttack / IA_Dodge). */
UENUM(BlueprintType)
enum class EWillStrike : uint8
{
	Jab,		// fast, low damage, high poise break
	Cross,		// committed, hip-driven
	Heavy		// C06+ Behemoth-weight strike (gated by mutation state)
};

/**
 * Batch 2's load-bearing new gameplay system: Will's bare-hand melee, first
 * exercised in the C02 mindscape (mirror fight, horde wave) and canonically in
 * C04 (gas-station kill, three-Feeder fight) and C06 (hospital fight).
 *
 * Canon constraints enforced here, not in Blueprint:
 *  - Canonical KILLS are always scripted finishers: when a target's poise/HP
 *    floor is reached, this component STOPS applying damage and broadcasts
 *    OnFinisherRequested; the scene's hybrid sequence (CS_HY_*) performs the
 *    canonical finisher (neck twist, elbow chain, choke, throw...). Free-form
 *    player kills of story-named targets are impossible by construction.
 *  - Will never attacks Grace or Arthur: friendly actors are excluded at the
 *    trace layer (tag Willpower.Combat.Protected), not by damage scaling.
 *  - Mutation gating: Heavy strikes and throw-class finishers only register
 *    when the mutation state is Behemoth_Expressed or later (C06+). Weaver
 *    auto-slip (pre-conscious dodge assist) activates from Sensation_Loss_1
 *    (identified C04) and is a defensive ASSIST, never an auto-attack.
 * Owner: AWillCharacter (added Batch 2). Callers: AWillPlayerController input
 * handlers. Callees: enemy AI damage interface, cutscene subsystem (finishers),
 * mutation component (gates), audio/VFX hooks via delegates.
 */
UCLASS(ClassGroup=(Willpower), meta=(BlueprintSpawnableComponent))
class WILLPOWER_API UWillCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	/** Input entry points (bound in AWillPlayerController; ignored while input mode != Gameplay). */
	UFUNCTION(BlueprintCallable, Category="Willpower|Combat")
	void RequestStrike(EWillStrike Strike);

	UFUNCTION(BlueprintCallable, Category="Willpower|Combat")
	void RequestDodge(FVector2D InputDirection);

	/** True while a strike montage window is open (blocks re-trigger; simple buffer of one input). */
	UFUNCTION(BlueprintPure, Category="Willpower|Combat")
	bool IsStriking() const { return bStriking; }

	/** Enables/disables the whole component per scene row (combat exists only where the manuscript fights). */
	UFUNCTION(BlueprintCallable, Category="Willpower|Combat")
	void SetCombatEnabled(bool bEnabled);

	UFUNCTION(BlueprintPure, Category="Willpower|Combat")
	bool IsCombatEnabled() const { return bCombatEnabled; }

	/** Poise/HP floor reached on a story-named target -> hybrid sequence takes over. */
	UPROPERTY(BlueprintAssignable, Category="Willpower|Combat")
	FOnFinisherRequested OnFinisherRequested;

	/** Non-named targets (mindscape horde bodies) may die in free combat. */
	UPROPERTY(BlueprintAssignable, Category="Willpower|Combat")
	FOnCombatTargetKilled OnCombatTargetKilled;

	/** Damage per strike, pre-mutation-multiplier. Tuned in BP defaults; data lives here so tests can assert it. */
	UPROPERTY(EditDefaultsOnly, Category="Willpower|Combat")
	float JabDamage = 12.f;

	UPROPERTY(EditDefaultsOnly, Category="Willpower|Combat")
	float CrossDamage = 24.f;

	UPROPERTY(EditDefaultsOnly, Category="Willpower|Combat")
	float HeavyDamage = 48.f;

	/** Melee reach for the strike sphere trace (cm). */
	UPROPERTY(EditDefaultsOnly, Category="Willpower|Combat")
	float StrikeReach = 180.f;

protected:
	virtual void BeginPlay() override;

private:
	bool ResolveStrikeTarget(AActor*& OutTarget) const;
	float DamageFor(EWillStrike Strike) const;
	bool StrikeAllowed(EWillStrike Strike) const;

	bool bCombatEnabled = false;
	bool bStriking = false;
};
