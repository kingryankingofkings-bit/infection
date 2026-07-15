// Game instance. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "WillGameInstance.generated.h"

UCLASS()
class WILLPOWER_API UWillGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
	virtual void Shutdown() override;
};
