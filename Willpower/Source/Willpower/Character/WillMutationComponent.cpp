// NEW OUTPUT (Batch 1).
#include "Character/WillMutationComponent.h"
#include "Core/WillChapterFlowSubsystem.h"
#include "Willpower.h"

void UWillMutationComponent::AdvanceTo(EWillMutationState NewState)
{
	if (NewState == State) { return; }
	if (static_cast<uint8>(NewState) < static_cast<uint8>(State))
	{
		// C01 progression is forward-only; regression would be a canon defect here.
		UE_LOG(LogWillpower, Error, TEXT("Mutation: refused regression %d -> %d"),
			static_cast<int32>(State), static_cast<int32>(NewState));
		return;
	}
	const EWillMutationState Old = State;
	State = NewState;
	UE_LOG(LogWillpower, Log, TEXT("Mutation: %d -> %d"), static_cast<int32>(Old), static_cast<int32>(NewState));
	OnMutationStateChanged.Broadcast(Old, NewState);

	if (const AActor* Owner = GetOwner())
	{
		if (const UWorld* World = Owner->GetWorld())
		{
			if (UGameInstance* GI = World->GetGameInstance())
			{
				if (UWillChapterFlowSubsystem* Flow = GI->GetSubsystem<UWillChapterFlowSubsystem>())
				{
					Flow->TrackMutationState(NewState);
				}
			}
		}
	}
}

float UWillMutationComponent::GetMoveSpeedMultiplier() const
{
	switch (State)
	{
	case EWillMutationState::Human:              return 1.0f;
	case EWillMutationState::Infected_Stage1:    return 0.85f; // numb fingers/toes: heavier feel (BEAT-C01-0290)
	case EWillMutationState::Infected_Stage2:    return 0.45f; // leg failing: forced slow/crawl window (BEAT-C01-0300)
	case EWillMutationState::Immortal_Onset:     return 1.0f;  // applied only inside cutscene; gameplay never runs in this state in C01
	case EWillMutationState::Immortal_Active:    return 1.0f;  // C02+: full speed; the cost is pain FX, not speed
	case EWillMutationState::Sensation_Loss_1:   return 1.0f;  // C04+: sensory loss, not motor loss (3.3.6)
	case EWillMutationState::Behemoth_Expressed: return 0.92f; // C06+: mass tax — "a debt called in early" (BEAT-C06-0060)
	default:                                     return 1.0f;
	}
}

float UWillMutationComponent::GetInputDegradation() const
{
	switch (State)
	{
	case EWillMutationState::Infected_Stage1: return 0.35f;
	case EWillMutationState::Infected_Stage2: return 0.75f;
	default:                                  return 0.f; // Batch 2 states degrade sensation/FX, never input authority
	}
}
