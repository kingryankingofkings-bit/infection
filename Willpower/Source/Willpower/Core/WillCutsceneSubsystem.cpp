// NEW OUTPUT (Batch 1).
#include "Core/WillCutsceneSubsystem.h"
#include "Core/WillPlayerController.h"
#include "Save/WillSaveSubsystem.h"
#include "Save/WillSaveGame.h"
#include "Willpower.h"
#include "LevelSequence.h"
#include "LevelSequencePlayer.h"
#include "LevelSequenceActor.h"
#include "Kismet/GameplayStatics.h"

void UWillCutsceneSubsystem::RegisterCutscene(FName CutsceneId, TSoftObjectPtr<ULevelSequence> Sequence)
{
	if (CutsceneId.IsNone() || Sequence.IsNull())
	{
		UE_LOG(LogWillpower, Warning, TEXT("Cutscene: invalid registration (%s)"), *CutsceneId.ToString());
		return;
	}
	Registry.Add(CutsceneId, Sequence);
}

bool UWillCutsceneSubsystem::RequestPlay(FName CutsceneId)
{
	if (IsPlaying())
	{
		UE_LOG(LogWillpower, Error, TEXT("Cutscene: refused '%s' — '%s' already playing"), *CutsceneId.ToString(), *ActiveCutsceneId.ToString());
		return false;
	}
	const TSoftObjectPtr<ULevelSequence>* Found = Registry.Find(CutsceneId);
	if (!Found)
	{
		UE_LOG(LogWillpower, Error, TEXT("Cutscene: '%s' not registered"), *CutsceneId.ToString());
		return false;
	}
	ULevelSequence* Sequence = Found->LoadSynchronous();
	UWorld* World = GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr;
	if (!Sequence || !World)
	{
		UE_LOG(LogWillpower, Error, TEXT("Cutscene: '%s' failed to load sequence or world missing"), *CutsceneId.ToString());
		return false;
	}

	FMovieSceneSequencePlaybackSettings Settings;
	Settings.bDisableMovementInput = true;
	Settings.bDisableLookAtInput = true;
	Settings.bHideHud = true;

	ALevelSequenceActor* OutActor = nullptr;
	ULevelSequencePlayer* Player = ULevelSequencePlayer::CreateLevelSequencePlayer(World, Sequence, Settings, OutActor);
	if (!Player)
	{
		UE_LOG(LogWillpower, Error, TEXT("Cutscene: '%s' player creation failed"), *CutsceneId.ToString());
		return false;
	}

	ActivePlayer = Player;
	ActiveActor = OutActor;
	ActiveCutsceneId = CutsceneId;
	SetPlayerInputLocked(true);
	Player->OnFinished.AddDynamic(this, &UWillCutsceneSubsystem::HandleSequenceFinished);
	Player->Play();
	UE_LOG(LogWillpower, Log, TEXT("Cutscene: playing '%s'"), *CutsceneId.ToString());
	OnCutsceneStarted.Broadcast(CutsceneId);
	return true;
}

bool UWillCutsceneSubsystem::RequestSkip()
{
	if (!IsPlaying() || !ActivePlayer) { return false; }

	UWillSaveSubsystem* Saves = GetGameInstance() ? GetGameInstance()->GetSubsystem<UWillSaveSubsystem>() : nullptr;
	UWillProfileSave* Profile = Saves ? Saves->GetProfile() : nullptr;
	const bool bSeenBefore = Profile && Profile->CompletedCutscenes.Contains(ActiveCutsceneId);
	if (!bSeenBefore)
	{
		UE_LOG(LogWillpower, Log, TEXT("Cutscene: skip refused for first viewing of '%s'"), *ActiveCutsceneId.ToString());
		return false;
	}
	// Jump to end so all event tracks (state application!) still fire.
	ActivePlayer->GoToEndAndStop();
	return true;
}

void UWillCutsceneSubsystem::HandleSequenceFinished()
{
	const FName Finished = ActiveCutsceneId;
	if (UWillSaveSubsystem* Saves = GetGameInstance() ? GetGameInstance()->GetSubsystem<UWillSaveSubsystem>() : nullptr)
	{
		if (UWillProfileSave* Profile = Saves->GetProfile())
		{
			Profile->CompletedCutscenes.AddUnique(Finished);
			Saves->SaveProfile();
		}
	}
	SetPlayerInputLocked(false);
	ActiveCutsceneId = NAME_None;
	ActivePlayer = nullptr;
	ActiveActor = nullptr;
	UE_LOG(LogWillpower, Log, TEXT("Cutscene: finished '%s'"), *Finished.ToString());
	OnCutsceneFinished.Broadcast(Finished);
}

void UWillCutsceneSubsystem::SetPlayerInputLocked(bool bLocked)
{
	UWorld* World = GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr;
	if (!World) { return; }
	if (AWillPlayerController* PC = Cast<AWillPlayerController>(UGameplayStatics::GetPlayerController(World, 0)))
	{
		PC->SetWillInputMode(bLocked ? EWillInputMode::CutsceneLocked : EWillInputMode::Gameplay);
	}
}
