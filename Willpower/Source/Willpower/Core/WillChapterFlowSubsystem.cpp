// NEW OUTPUT (Batch 1).
#include "Core/WillChapterFlowSubsystem.h"
#include "Core/WillCanonStateSubsystem.h"
#include "Core/WillCutsceneSubsystem.h"
#include "Willpower.h"
#include "Engine/DataTable.h"

void UWillChapterFlowSubsystem::AdvanceToChapter(EWillChapter Chapter)
{
	CurrentChapter = Chapter;
	CurrentSceneId = NAME_None;
	UE_LOG(LogWillpower, Log, TEXT("Flow: chapter -> %d"), static_cast<int32>(Chapter));
	// Map opening is performed by the Blueprint flow config (BP_WillFlowConfig)
	// listening to OnSceneChanged / chapter change; C++ stays map-name agnostic
	// so map renames never require a code change.
	OnSceneChanged.Broadcast(CurrentChapter, CurrentSceneId);
}

bool UWillChapterFlowSubsystem::EnterScene(FName SceneId)
{
	const FWillSceneRow* Row = FindScene(SceneId);
	if (!Row)
	{
		UE_LOG(LogWillpower, Error, TEXT("Flow: unknown scene '%s'"), *SceneId.ToString());
		return false;
	}
	UGameInstance* GI = GetGameInstance();
	UWillCanonStateSubsystem* Canon = GI ? GI->GetSubsystem<UWillCanonStateSubsystem>() : nullptr;
	if (Canon && !Canon->HasAllFlags(Row->RequiredFlags))
	{
		UE_LOG(LogWillpower, Error, TEXT("Flow: scene '%s' blocked — missing required canon flags (anti-sequence-break)"), *SceneId.ToString());
		return false;
	}

	CurrentSceneId = SceneId;
	ActiveObjectiveId = Row->EntryObjectiveId;
	UE_LOG(LogWillpower, Log, TEXT("Flow: scene -> %s (activity=%d)"), *SceneId.ToString(), static_cast<int32>(Row->WillActivity));
	OnSceneChanged.Broadcast(CurrentChapter, CurrentSceneId);

	if (!Row->EntryCutsceneId.IsNone())
	{
		if (UWillCutsceneSubsystem* Cutscenes = GI ? GI->GetSubsystem<UWillCutsceneSubsystem>() : nullptr)
		{
			Cutscenes->RequestPlay(Row->EntryCutsceneId);
		}
	}
	return true;
}

bool UWillChapterFlowSubsystem::CompleteSceneAndAdvance(FName NextSceneId)
{
	const FWillSceneRow* Row = FindScene(CurrentSceneId);
	if (Row)
	{
		if (UGameInstance* GI = GetGameInstance())
		{
			if (UWillCanonStateSubsystem* Canon = GI->GetSubsystem<UWillCanonStateSubsystem>())
			{
				for (const FName& Flag : Row->ExitFlags)
				{
					Canon->SetFlag(Flag, true);
				}
			}
		}
	}
	return NextSceneId.IsNone() ? true : EnterScene(NextSceneId);
}

void UWillChapterFlowSubsystem::RegisterSceneTable(EWillChapter Chapter, UDataTable* Table)
{
	if (!Table)
	{
		UE_LOG(LogWillpower, Warning, TEXT("Flow: null scene table for chapter %d"), static_cast<int32>(Chapter));
		return;
	}
	SceneTables.Add(Chapter, Table);
}

void UWillChapterFlowSubsystem::ResumeFromSave(EWillChapter Chapter, FName SceneId, FName ObjectiveId,
                                               EWillMutationState Mutation, float InfectionSeconds)
{
	CurrentChapter = Chapter;
	ActiveObjectiveId = ObjectiveId;
	TrackedMutation = Mutation;
	InfectionElapsedSeconds = InfectionSeconds;
	// Scene entry (and its map open) is driven by BP_WillFlowConfig after the
	// chapter map finishes loading; store the target so it can query it.
	CurrentSceneId = SceneId;
	UE_LOG(LogWillpower, Log, TEXT("Flow: resume chapter=%d scene=%s"), static_cast<int32>(Chapter), *SceneId.ToString());
	OnSceneChanged.Broadcast(CurrentChapter, CurrentSceneId);
}

const FWillSceneRow* UWillChapterFlowSubsystem::FindScene(FName SceneId) const
{
	if (SceneId.IsNone()) { return nullptr; }
	const TObjectPtr<UDataTable>* Table = SceneTables.Find(CurrentChapter);
	if (!Table || !*Table) { return nullptr; }
	return (*Table)->FindRow<FWillSceneRow>(SceneId, TEXT("WillChapterFlow"), /*bWarnIfMissing*/ false);
}
