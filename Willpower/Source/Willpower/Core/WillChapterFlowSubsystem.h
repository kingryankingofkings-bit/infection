// Chapter/scene state machine. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Core/WillTypes.h"
#include "WillChapterFlowSubsystem.generated.h"

class UDataTable;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSceneChanged, EWillChapter, Chapter, FName, SceneId);

/**
 * Owns the chapter pointer and per-chapter scene progression (data-driven via
 * DT_Scenes_* DataTables registered in Blueprint config asset BP_WillFlowConfig).
 * Anti-sequence-break: a scene cannot be entered unless its RequiredFlags are
 * all present in canon state.
 */
UCLASS()
class WILLPOWER_API UWillChapterFlowSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Willpower|Flow")
	void AdvanceToChapter(EWillChapter Chapter);

	/** Enter a scene by ID. Validates RequiredFlags; plays entry cutscene / activates entry objective per the scene row. */
	UFUNCTION(BlueprintCallable, Category="Willpower|Flow")
	bool EnterScene(FName SceneId);

	/** Called by triggers/objectives/cutscene-end to close the current scene and enter the next. */
	UFUNCTION(BlueprintCallable, Category="Willpower|Flow")
	bool CompleteSceneAndAdvance(FName NextSceneId);

	/** Registered from Blueprint at boot (one table per chapter). */
	UFUNCTION(BlueprintCallable, Category="Willpower|Flow")
	void RegisterSceneTable(EWillChapter Chapter, UDataTable* Table);

	void ResumeFromSave(EWillChapter Chapter, FName SceneId, FName ObjectiveId,
	                    EWillMutationState Mutation, float InfectionSeconds);

	UFUNCTION(BlueprintPure, Category="Willpower|Flow") EWillChapter GetChapter() const { return CurrentChapter; }
	UFUNCTION(BlueprintPure, Category="Willpower|Flow") FName GetSceneId() const { return CurrentSceneId; }
	UFUNCTION(BlueprintPure, Category="Willpower|Flow") FName GetActiveObjectiveId() const { return ActiveObjectiveId; }
	UFUNCTION(BlueprintCallable, Category="Willpower|Flow") void SetActiveObjectiveId(FName Id) { ActiveObjectiveId = Id; }

	// Mirrored Will state for save writes (updated by AWillCharacter/cutscene event tracks).
	UFUNCTION(BlueprintCallable, Category="Willpower|Flow") void TrackMutationState(EWillMutationState S) { TrackedMutation = S; }
	UFUNCTION(BlueprintPure, Category="Willpower|Flow") EWillMutationState GetTrackedMutationState() const { return TrackedMutation; }
	UFUNCTION(BlueprintCallable, Category="Willpower|Flow") void SetInfectionElapsedSeconds(float S) { InfectionElapsedSeconds = S; }
	UFUNCTION(BlueprintPure, Category="Willpower|Flow") float GetInfectionElapsedSeconds() const { return InfectionElapsedSeconds; }

	UPROPERTY(BlueprintAssignable, Category="Willpower|Flow")
	FOnSceneChanged OnSceneChanged;

private:
	const FWillSceneRow* FindScene(FName SceneId) const;

	EWillChapter CurrentChapter = EWillChapter::Boot;
	FName CurrentSceneId;
	FName ActiveObjectiveId;
	EWillMutationState TrackedMutation = EWillMutationState::Human;
	float InfectionElapsedSeconds = 0.f;

	UPROPERTY() TMap<EWillChapter, TObjectPtr<UDataTable>> SceneTables;
};
