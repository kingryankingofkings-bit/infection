// Base game mode. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WillGameModeBase.generated.h"

/**
 * One game mode for the whole game (linear single-player). Menu vs. gameplay
 * behavior is driven by the map's World Settings override of DefaultPawnClass
 * (MAP_Boot / MAP_PRE_Cinematic use a SpectatorPawn-null setup; chapter maps
 * spawn AWillCharacter). Forwards tick to the objective subsystem (narrative
 * timer channel).
 */
UCLASS()
class WILLPOWER_API AWillGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AWillGameModeBase();
	virtual void Tick(float DeltaSeconds) override;
};
