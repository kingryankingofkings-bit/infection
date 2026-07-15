// NEW OUTPUT (Batch 1).
#include "Core/WillObjectiveSubsystem.h"
#include "Core/WillChapterFlowSubsystem.h"
#include "Willpower.h"

void UWillObjectiveSubsystem::Tick(float DeltaTime)
{
	// Ticked from AWillGameModeBase::Tick (GameInstance subsystems have no
	// native tick; the game mode forwards).
	if (bTimerActive && RemainingSeconds > 0.f)
	{
		RemainingSeconds = FMath::Max(0.f, RemainingSeconds - DeltaTime);
		OnInfectionTimerTick.Broadcast(RemainingSeconds);
		if (UWillChapterFlowSubsystem* Flow = GetGameInstance() ? GetGameInstance()->GetSubsystem<UWillChapterFlowSubsystem>() : nullptr)
		{
			Flow->SetInfectionElapsedSeconds(57.f * 60.f - RemainingSeconds);
		}
	}
}

void UWillObjectiveSubsystem::SetObjective(FName ObjectiveId, FText DisplayText)
{
	ActiveObjectiveId = ObjectiveId;
	UE_LOG(LogWillpower, Log, TEXT("Objective: %s"), *ObjectiveId.ToString());
	OnObjectiveChanged.Broadcast(ObjectiveId, DisplayText);
}

void UWillObjectiveSubsystem::ClearObjective()
{
	ActiveObjectiveId = NAME_None;
	OnObjectiveChanged.Broadcast(NAME_None, FText::GetEmpty());
}

void UWillObjectiveSubsystem::StartInfectionTimer(float StartSeconds)
{
	bTimerActive = true;
	RemainingSeconds = StartSeconds;
	UE_LOG(LogWillpower, Log, TEXT("InfectionTimer: started at %.0f s"), StartSeconds);
	OnInfectionTimerTick.Broadcast(RemainingSeconds);
}

void UWillObjectiveSubsystem::PinInfectionTimer(float InRemainingSeconds)
{
	RemainingSeconds = InRemainingSeconds;
	OnInfectionTimerTick.Broadcast(RemainingSeconds);
}

void UWillObjectiveSubsystem::StopInfectionTimer()
{
	bTimerActive = false;
	UE_LOG(LogWillpower, Log, TEXT("InfectionTimer: stopped at %.0f s remaining"), RemainingSeconds);
}
