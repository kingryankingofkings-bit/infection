// Save schema. NEW OUTPUT (Batch 1). MODIFIED (Batch 2): schema v2 — party/vitality/object-state fields.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Core/WillTypes.h"
#include "WillSaveGame.generated.h"

/**
 * Versioned progress save. Scene-granular: resume re-enters the stored scene
 * from its entry point (cutscenes are atomic; saves happen only at scene
 * boundaries and checkpoint actors, never mid-cutscene).
 */
UCLASS()
class WILLPOWER_API UWillSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	/** Bump on any schema change; UWillSaveSubsystem::Migrate handles older versions.
	 *  v2 (Batch 2): +GraceVitality, +bArthurInParty/ArthurStance, +ObjectStates.
	 *  Migration v1->v2: absent fields load as their defaults below (Normal /
	 *  false / GuardedFollow / empty) — correct for every v1 save, all of which
	 *  predate C04. */
	static constexpr int32 CurrentSchemaVersion = 2;

	UPROPERTY() int32 SchemaVersion = CurrentSchemaVersion;

	// --- progress ---
	UPROPERTY() EWillChapter Chapter = EWillChapter::Boot;
	UPROPERTY() FName SceneId;                    // e.g. SCN-C01-06
	UPROPERTY() FName CheckpointId;               // e.g. SAVE_C01_HOUSE_EXIT
	UPROPERTY() TArray<FName> CanonFlags;         // serialized from UWillCanonStateSubsystem
	UPROPERTY() FName ActiveObjectiveId;

	// --- Will ---
	UPROPERTY() EWillMutationState MutationState = EWillMutationState::Human;
	UPROPERTY() float InfectionElapsedSeconds = 0.f;   // narrative timer channel (57:00 baseline)
	UPROPERTY() float HealthNormalized = 1.f;

	// --- party & continuity (schema v2, Batch 2) ---
	UPROPERTY() uint8 GraceVitality = 0;          // EGraceVitality as uint8 (Normal)
	UPROPERTY() bool bArthurInParty = false;      // true from CE_C04_ARTHUR_MET, false during C05 detach window
	UPROPERTY() uint8 ArthurStance = 0;           // EArthurStance as uint8 (GuardedFollow)
	UPROPERTY() TMap<FName, FName> ObjectStates;  // continuity objects: OBJ-FLOWER-01 -> Fresh/Wilted, DL_C03_MapState -> v1/v2, ...

	// --- meta ---
	UPROPERTY() FDateTime SavedAtUtc;
	UPROPERTY() float TotalPlaySeconds = 0.f;
};

/** Profile/settings save (separate slot; survives New Game). */
UCLASS()
class WILLPOWER_API UWillProfileSave : public USaveGame
{
	GENERATED_BODY()

public:
	static constexpr int32 CurrentSchemaVersion = 1;
	UPROPERTY() int32 SchemaVersion = CurrentSchemaVersion;

	// Audio
	UPROPERTY() float MasterVolume = 1.f;
	UPROPERTY() float MusicVolume = 1.f;
	UPROPERTY() float SfxVolume = 1.f;
	UPROPERTY() float DialogueVolume = 1.f;

	// Accessibility / UX
	UPROPERTY() bool bSubtitles = true;              // default ON
	UPROPERTY() int32 SubtitleSize = 1;              // 0 small / 1 medium / 2 large
	UPROPERTY() bool bSubtitleBackground = true;
	UPROPERTY() bool bReduceCameraShake = false;
	UPROPERTY() bool bHoldToSprint = true;           // false = toggle
	UPROPERTY() float LookSensitivity = 1.f;
	UPROPERTY() float GamepadDeadZone = 0.2f;
	UPROPERTY() bool bInvertY = false;

	// Cutscene-seen registry (enables skip on repeat playthroughs)
	UPROPERTY() TArray<FName> CompletedCutscenes;
};
