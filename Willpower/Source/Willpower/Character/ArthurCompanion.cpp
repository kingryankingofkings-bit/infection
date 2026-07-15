// NEW OUTPUT (Batch 2).
#include "Character/ArthurCompanion.h"
#include "Willpower.h"

AArthurCompanion::AArthurCompanion()
{
	PrimaryActorTick.bCanEverTick = false;
	// Structural friendly exclusion for Will's combat traces (WillCombatComponent).
	Tags.Add(FName(TEXT("Willpower.Combat.Protected")));
}

void AArthurCompanion::PossessedBy(AController* NewController)
{
	// IMMUTABLE Will-only rule: Arthur may only ever be driven by AI.
	if (NewController && NewController->IsPlayerController())
	{
		UE_LOG(LogWillpower, Error,
			TEXT("RELEASE-BLOCKING: player possession of Arthur refused (mandate 3.1A)."));
		NewController->UnPossess();
		return;
	}
	Super::PossessedBy(NewController);
}

void AArthurCompanion::SetStance(EArthurStance NewStance)
{
	if (Stance == NewStance) { return; }
	Stance = NewStance;
	UE_LOG(LogWillpower, Log, TEXT("Arthur stance -> %d"), static_cast<int32>(NewStance));
}
