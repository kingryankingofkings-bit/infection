// NEW OUTPUT (Batch 1).
#include "Core/WillGameInstance.h"
#include "Save/WillSaveSubsystem.h"
#include "Willpower.h"

void UWillGameInstance::Init()
{
	Super::Init();
	UE_LOG(LogWillpower, Log, TEXT("Willpower GameInstance Init (subsystems auto-created; profile loaded by SaveSubsystem)"));
}

void UWillGameInstance::Shutdown()
{
	if (UWillSaveSubsystem* Saves = GetSubsystem<UWillSaveSubsystem>())
	{
		Saves->SaveProfile();
	}
	Super::Shutdown();
}
