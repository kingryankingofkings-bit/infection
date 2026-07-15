// Will Power — the sole playable character. NEW OUTPUT (Batch 1).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Core/WillTypes.h"
#include "WillCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UWillMutationComponent;
class UWillInteractionComponent;
class UInputAction;
struct FInputActionValue;
class AGraceCompanion;

/**
 * Third-person character for Will. Enhanced Input bindings are wired in C++
 * against UInputAction assets assigned in BP_WillCharacter. Movement respects
 * the mutation component's degradation (infection stages) and the carry-Grace
 * state (no sprint while carrying is FALSE in C01 — the manuscript has Will
 * running hard while carrying her; carrying instead disables interaction and
 * narrows the corridor camera).
 */
UCLASS()
class WILLPOWER_API AWillCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AWillCharacter();

	UFUNCTION(BlueprintPure, Category="Willpower") UWillMutationComponent* GetMutation() const { return Mutation; }
	UFUNCTION(BlueprintPure, Category="Willpower") UWillInteractionComponent* GetInteraction() const { return Interaction; }

	/** Attach/detach Grace for carried traversal beats (scripted callers only). */
	UFUNCTION(BlueprintCallable, Category="Willpower")
	void SetCarryingGrace(AGraceCompanion* Grace, bool bCarry);

	UFUNCTION(BlueprintPure, Category="Willpower")
	bool IsCarryingGrace() const { return CarriedGrace != nullptr; }

	// --- Input action assets (assigned in BP_WillCharacter) ---
	UPROPERTY(EditDefaultsOnly, Category="Willpower|Input") TObjectPtr<UInputAction> IA_Move;
	UPROPERTY(EditDefaultsOnly, Category="Willpower|Input") TObjectPtr<UInputAction> IA_Look;
	UPROPERTY(EditDefaultsOnly, Category="Willpower|Input") TObjectPtr<UInputAction> IA_Sprint;
	UPROPERTY(EditDefaultsOnly, Category="Willpower|Input") TObjectPtr<UInputAction> IA_Interact;
	UPROPERTY(EditDefaultsOnly, Category="Willpower|Input") TObjectPtr<UInputAction> IA_Pause;

	UPROPERTY(EditAnywhere, Category="Willpower|Movement") float WalkSpeed = 350.f;
	UPROPERTY(EditAnywhere, Category="Willpower|Movement") float SprintSpeed = 620.f;

protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaSeconds) override;

	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void HandleSprintStart(const FInputActionValue& Value);
	void HandleSprintEnd(const FInputActionValue& Value);
	void HandleInteract(const FInputActionValue& Value);
	void HandlePause(const FInputActionValue& Value);

	UPROPERTY(VisibleAnywhere, Category="Willpower") TObjectPtr<USpringArmComponent> SpringArm;
	UPROPERTY(VisibleAnywhere, Category="Willpower") TObjectPtr<UCameraComponent> Camera;
	UPROPERTY(VisibleAnywhere, Category="Willpower") TObjectPtr<UWillMutationComponent> Mutation;
	UPROPERTY(VisibleAnywhere, Category="Willpower") TObjectPtr<UWillInteractionComponent> Interaction;

private:
	void RefreshMoveSpeed();
	bool bSprinting = false;
	UPROPERTY() TObjectPtr<AGraceCompanion> CarriedGrace;
};
