// Save/load owner. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Core/WillTypes.h"
#include "WillSaveSubsystem.generated.h"

class UWillSaveGame;
class UWillProfileSave;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSaveWritten);

UCLASS()
class WILLPOWER_API UWillSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Writes the progress slot from live subsystem state. Refused while a cutscene is playing (saves are boundary-only). */
	UFUNCTION(BlueprintCallable, Category="Willpower|Save")
	bool WriteCheckpoint(FName CheckpointId);

	/** True if a progress save exists (drives Continue button). */
	UFUNCTION(BlueprintPure, Category="Willpower|Save")
	bool HasProgressSave() const;

	/** Loads the progress slot and hydrates CanonState/ChapterFlow. Returns false on missing/corrupt slot. */
	UFUNCTION(BlueprintCallable, Category="Willpower|Save")
	bool LoadAndApplyProgress();

	/** Deletes progress (New Game over an existing save asks for confirmation at the UI layer, not here). */
	UFUNCTION(BlueprintCallable, Category="Willpower|Save")
	void ResetProgress();

	UFUNCTION(BlueprintPure, Category="Willpower|Save")
	UWillProfileSave* GetProfile();

	UFUNCTION(BlueprintCallable, Category="Willpower|Save")
	void SaveProfile();

	UPROPERTY(BlueprintAssignable, Category="Willpower|Save")
	FOnSaveWritten OnSaveWritten;

	static const FString ProgressSlot;
	static const FString ProfileSlot;

private:
	/** Migrates older schema versions in place; returns false if unmigratable (treated as corrupt). */
	bool Migrate(UWillSaveGame* Save) const;

	UPROPERTY() TObjectPtr<UWillProfileSave> Profile;
};
