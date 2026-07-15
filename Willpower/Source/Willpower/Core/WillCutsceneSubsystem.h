// Cutscene playback authority. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "WillCutsceneSubsystem.generated.h"

class ULevelSequence;
class ULevelSequencePlayer;
class ALevelSequenceActor;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCutsceneEvent, FName, CutsceneId);

/**
 * Plays registered Level Sequences by cutscene ID (CS_*/CS_HY_*), enforcing:
 *  - full input lock for the duration (via AWillPlayerController),
 *  - no saves during playback,
 *  - skip only when the profile has completed this cutscene before,
 *  - completion registration for the skip system.
 * Registration is data-driven from BP_WillFlowConfig (soft references so
 * chapters cook independently).
 */
UCLASS()
class WILLPOWER_API UWillCutsceneSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Willpower|Cutscene")
	void RegisterCutscene(FName CutsceneId, TSoftObjectPtr<ULevelSequence> Sequence);

	UFUNCTION(BlueprintCallable, Category="Willpower|Cutscene")
	bool RequestPlay(FName CutsceneId);

	/** Hold-to-skip target; only honored if the profile marks this cutscene completed before. */
	UFUNCTION(BlueprintCallable, Category="Willpower|Cutscene")
	bool RequestSkip();

	UFUNCTION(BlueprintPure, Category="Willpower|Cutscene")
	bool IsPlaying() const { return ActiveCutsceneId != NAME_None; }

	UFUNCTION(BlueprintPure, Category="Willpower|Cutscene")
	FName GetActiveCutsceneId() const { return ActiveCutsceneId; }

	UPROPERTY(BlueprintAssignable, Category="Willpower|Cutscene") FOnCutsceneEvent OnCutsceneStarted;
	UPROPERTY(BlueprintAssignable, Category="Willpower|Cutscene") FOnCutsceneEvent OnCutsceneFinished;

private:
	UFUNCTION() void HandleSequenceFinished();
	void SetPlayerInputLocked(bool bLocked);

	UPROPERTY() TMap<FName, TSoftObjectPtr<ULevelSequence>> Registry;
	UPROPERTY() TObjectPtr<ULevelSequencePlayer> ActivePlayer;
	UPROPERTY() TObjectPtr<ALevelSequenceActor> ActiveActor;
	FName ActiveCutsceneId;
};
