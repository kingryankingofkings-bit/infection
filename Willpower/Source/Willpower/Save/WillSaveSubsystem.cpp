// NEW OUTPUT (Batch 1).
#include "Save/WillSaveSubsystem.h"
#include "Save/WillSaveGame.h"
#include "Core/WillCanonStateSubsystem.h"
#include "Core/WillChapterFlowSubsystem.h"
#include "Core/WillCutsceneSubsystem.h"
#include "Willpower.h"
#include "Kismet/GameplayStatics.h"

const FString UWillSaveSubsystem::ProgressSlot(TEXT("WillpowerProgress"));
const FString UWillSaveSubsystem::ProfileSlot(TEXT("WillpowerProfile"));

void UWillSaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// Profile loads eagerly so menus/settings have data at boot.
	if (UGameplayStatics::DoesSaveGameExist(ProfileSlot, 0))
	{
		Profile = Cast<UWillProfileSave>(UGameplayStatics::LoadGameFromSlot(ProfileSlot, 0));
	}
	if (!Profile)
	{
		Profile = Cast<UWillProfileSave>(UGameplayStatics::CreateSaveGameObject(UWillProfileSave::StaticClass()));
		UE_LOG(LogWillpower, Log, TEXT("Save: created fresh profile"));
	}
}

bool UWillSaveSubsystem::WriteCheckpoint(FName CheckpointId)
{
	UGameInstance* GI = GetGameInstance();
	if (!GI) { return false; }

	UWillCutsceneSubsystem* Cutscenes = GI->GetSubsystem<UWillCutsceneSubsystem>();
	if (Cutscenes && Cutscenes->IsPlaying())
	{
		UE_LOG(LogWillpower, Warning, TEXT("Save: refused checkpoint '%s' during cutscene (saves are boundary-only)"), *CheckpointId.ToString());
		return false;
	}
	UWillCanonStateSubsystem* Canon = GI->GetSubsystem<UWillCanonStateSubsystem>();
	UWillChapterFlowSubsystem* Flow = GI->GetSubsystem<UWillChapterFlowSubsystem>();
	if (!Canon || !Flow) { return false; }

	UWillSaveGame* Save = Cast<UWillSaveGame>(UGameplayStatics::CreateSaveGameObject(UWillSaveGame::StaticClass()));
	if (!Save) { return false; }

	Save->Chapter = Flow->GetChapter();
	Save->SceneId = Flow->GetSceneId();
	Save->CheckpointId = CheckpointId;
	Save->CanonFlags = Canon->GetAllFlags().Array();
	Save->ActiveObjectiveId = Flow->GetActiveObjectiveId();
	Save->MutationState = Flow->GetTrackedMutationState();
	Save->InfectionElapsedSeconds = Flow->GetInfectionElapsedSeconds();
	Save->SavedAtUtc = FDateTime::UtcNow();

	const bool bOk = UGameplayStatics::SaveGameToSlot(Save, ProgressSlot, 0);
	UE_LOG(LogWillpower, Log, TEXT("Save: checkpoint '%s' %s"), *CheckpointId.ToString(), bOk ? TEXT("written") : TEXT("FAILED"));
	if (bOk) { OnSaveWritten.Broadcast(); }
	return bOk;
}

bool UWillSaveSubsystem::HasProgressSave() const
{
	return UGameplayStatics::DoesSaveGameExist(ProgressSlot, 0);
}

bool UWillSaveSubsystem::LoadAndApplyProgress()
{
	UGameInstance* GI = GetGameInstance();
	if (!GI || !HasProgressSave()) { return false; }

	UWillSaveGame* Save = Cast<UWillSaveGame>(UGameplayStatics::LoadGameFromSlot(ProgressSlot, 0));
	if (!Save || !Migrate(Save))
	{
		UE_LOG(LogWillpower, Error, TEXT("Save: progress slot missing or corrupt; Continue unavailable"));
		return false;
	}

	if (UWillCanonStateSubsystem* Canon = GI->GetSubsystem<UWillCanonStateSubsystem>())
	{
		Canon->RestoreFlags(TSet<FName>(Save->CanonFlags));
	}
	if (UWillChapterFlowSubsystem* Flow = GI->GetSubsystem<UWillChapterFlowSubsystem>())
	{
		Flow->ResumeFromSave(Save->Chapter, Save->SceneId, Save->ActiveObjectiveId,
		                     Save->MutationState, Save->InfectionElapsedSeconds);
	}
	return true;
}

void UWillSaveSubsystem::ResetProgress()
{
	if (HasProgressSave())
	{
		UGameplayStatics::DeleteGameInSlot(ProgressSlot, 0);
		UE_LOG(LogWillpower, Log, TEXT("Save: progress reset"));
	}
}

UWillProfileSave* UWillSaveSubsystem::GetProfile()
{
	return Profile;
}

void UWillSaveSubsystem::SaveProfile()
{
	if (Profile)
	{
		UGameplayStatics::SaveGameToSlot(Profile, ProfileSlot, 0);
	}
}

bool UWillSaveSubsystem::Migrate(UWillSaveGame* Save) const
{
	if (!Save) { return false; }
	if (Save->SchemaVersion > UWillSaveGame::CurrentSchemaVersion)
	{
		return false; // newer than this build: treat as unloadable, do not guess
	}
	// v1 is the first shipped schema; future migrations chain here (v1->v2->...).
	Save->SchemaVersion = UWillSaveGame::CurrentSchemaVersion;
	return true;
}
