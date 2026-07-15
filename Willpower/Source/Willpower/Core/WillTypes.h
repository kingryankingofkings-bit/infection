// Shared enums/structs for the Willpower adaptation. NEW OUTPUT (Batch 1).
// Canon authority: canonauthority.md (CanonBible). IDs mirror the master ledgers.
#pragma once

#include "CoreMinimal.h"
#include "WillTypes.generated.h"

/** Chapters in manuscript order. Values are stable; never reorder (save-serialized). */
UENUM(BlueprintType)
enum class EWillChapter : uint8
{
	Boot        = 0,
	Prelude     = 1,
	Chapter01   = 2,
	Chapter02   = 3,
	Chapter03   = 4,
	Chapter04   = 5,
	Chapter05   = 6,
	Chapter06   = 7,
	Chapter07   = 8,
	Chapter08   = 9,
	Chapter09   = 10,
	Chapter10   = 11,
	Chapter11   = 12,
	Chapter12   = 13,
	Chapter13   = 14,
	Chapter14   = 15,
	Chapter15   = 16,
	Chapter16   = 17,
	Chapter17   = 18,
	Chapter18   = 19,
	Chapter19   = 20,
	Chapter20   = 21,
	Chapter21   = 22,
	Chapter22   = 23,
	Chapter23   = 24,
	Chapter24   = 25,
	Chapter25   = 26,
	Chapter26   = 27,
	Chapter27   = 28,
	Chapter28   = 29,
	Credits     = 30
};

/**
 * Will's mutation/infection condition. This is a progressing condition, not a
 * skill tree (Mutation_State_Ledger.md). Batch 1 uses Human..Immortal_Onset;
 * later batches append (values stable, append-only).
 */
UENUM(BlueprintType)
enum class EWillMutationState : uint8
{
	Human            = 0,
	Infected_Stage1  = 1,	// numb fingers -> input weight increased (BEAT-C01-0290)
	Infected_Stage2  = 2,	// leg failure -> forced walk/crawl (BEAT-C01-0300)
	Immortal_Onset   = 3,	// bite seals during CS_C01_030 (BEAT-C01-0350)
	// --- Batch 2 (append-only; values stable) ---
	Immortal_Active  = 4,	// C02 wake: regeneration running, agony constant (BEAT-C02-0250)
	Sensation_Loss_1 = 5,	// C04 "thin glove" palms — canonauthority 3.3.6 marker (BEAT-C04-0270)
	Behemoth_Expressed = 6	// C06 hospital eruption: Behemoth armor + Brute force + Weaver reflex active (BEAT-C06-0060)
};

/** Will activity classification per scene (mirrors the master ledgers). */
UENUM(BlueprintType)
enum class EWillActivityStatus : uint8
{
	WillActiveGameplay,
	WillActiveHybrid,
	WillInactiveCutscene
};

/** Input mode requested by game flow. Owner: AWillPlayerController. */
UENUM(BlueprintType)
enum class EWillInputMode : uint8
{
	Menu,
	Gameplay,
	CutsceneLocked
};

/** A scene row (per-chapter scene state machine). Data-driven via DT_Scenes_*. */
USTRUCT(BlueprintType)
struct FWillSceneRow : public FTableRowBase
{
	GENERATED_BODY()

	/** e.g. SCN-C01-05 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Willpower")
	FName SceneId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Willpower")
	EWillChapter Chapter = EWillChapter::Boot;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Willpower")
	EWillActivityStatus WillActivity = EWillActivityStatus::WillActiveGameplay;

	/** Objective activated on scene entry (empty = none). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Willpower")
	FName EntryObjectiveId;

	/** Cutscene played on scene entry (empty = none). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Willpower")
	FName EntryCutsceneId;

	/** Canon flags that must already be true to enter (anti-sequence-break gate). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Willpower")
	TArray<FName> RequiredFlags;

	/** Flags set when the scene exits. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Willpower")
	TArray<FName> ExitFlags;

	/** Whether an autosave checkpoint is written on scene entry. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Willpower")
	bool bCheckpointOnEntry = false;
};
