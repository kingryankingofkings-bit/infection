// NEW OUTPUT (Batch 1).
#include "Core/WillGameModeBase.h"
#include "Core/WillObjectiveSubsystem.h"
#include "Core/WillPlayerController.h"

AWillGameModeBase::AWillGameModeBase()
{
	PrimaryActorTick.bCanEverTick = true;
	PlayerControllerClass = AWillPlayerController::StaticClass();
	// DefaultPawnClass is set per-map: BP_WillCharacter (chapter maps) or none (boot/cinematic maps).
}

void AWillGameModeBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UWillObjectiveSubsystem* Objectives = GI->GetSubsystem<UWillObjectiveSubsystem>())
		{
			Objectives->Tick(DeltaSeconds);
		}
	}
}
