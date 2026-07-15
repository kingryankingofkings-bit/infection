// NEW OUTPUT (Batch 1).
#include "Interaction/WillInteractionComponent.h"
#include "Interaction/WillInteractable.h"
#include "Willpower.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"

UWillInteractionComponent::UWillInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f; // focus re-evaluation at 10 Hz is ample
}

void UWillInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateFocus();
}

void UWillInteractionComponent::UpdateFocus()
{
	AActor* Owner = GetOwner();
	if (!Owner) { return; }

	FVector ViewLoc = Owner->GetActorLocation();
	FVector ViewDir = Owner->GetActorForwardVector();
	if (const APawn* Pawn = Cast<APawn>(Owner))
	{
		if (const APlayerController* PC = Cast<APlayerController>(Pawn->GetController()))
		{
			FRotator ViewRot;
			PC->GetPlayerViewPoint(ViewLoc, ViewRot);
			ViewDir = ViewRot.Vector();
		}
	}

	TArray<AActor*> Overlaps;
	UKismetSystemLibrary::SphereOverlapActors(
		this, Owner->GetActorLocation(), InteractRadius,
		{ UEngineTypes::ConvertToObjectType(ECC_WorldDynamic), UEngineTypes::ConvertToObjectType(ECC_WorldStatic) },
		nullptr, { Owner }, Overlaps);

	AActor* Best = nullptr;
	float BestDot = ViewConeDot;
	for (AActor* Candidate : Overlaps)
	{
		if (!Candidate || !Candidate->Implements<UWillInteractable>()) { continue; }
		if (!IWillInteractable::Execute_CanInteract(Candidate, Owner)) { continue; }
		const FVector To = (Candidate->GetActorLocation() - ViewLoc).GetSafeNormal();
		const float Dot = static_cast<float>(FVector::DotProduct(ViewDir, To));
		if (Dot > BestDot)
		{
			BestDot = Dot;
			Best = Candidate;
		}
	}

	if (Best != Focused.Get())
	{
		Focused = Best;
		const FText Prompt = Best ? IWillInteractable::Execute_GetPromptText(Best) : FText::GetEmpty();
		OnFocusChanged.Broadcast(Best, Prompt);
	}
}

bool UWillInteractionComponent::TryInteract()
{
	AActor* Target = Focused.Get();
	AActor* Owner = GetOwner();
	if (!Target || !Owner) { return false; }
	if (!IWillInteractable::Execute_CanInteract(Target, Owner)) { return false; }

	UE_LOG(LogWillpower, Log, TEXT("Interact: %s"), *Target->GetName());
	IWillInteractable::Execute_Interact(Target, Owner);
	return true;
}
