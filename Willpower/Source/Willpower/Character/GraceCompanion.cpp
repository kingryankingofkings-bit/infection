// NEW OUTPUT (Batch 1). MODIFIED (Batch 2): vitality states (SYS-B2-03).
#include "Character/GraceCompanion.h"
#include "Character/WillCharacter.h"
#include "Core/WillCanonStateSubsystem.h"
#include "Willpower.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AGraceCompanion::AGraceCompanion()
{
	PrimaryActorTick.bCanEverTick = false;
	GetCapsuleComponent()->InitCapsuleSize(24.f, 58.f); // six-year-old proportions
	GetCharacterMovement()->MaxWalkSpeed = 300.f;
	AutoPossessPlayer = EAutoReceiveInput::Disabled;
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void AGraceCompanion::PossessedBy(AController* NewController)
{
	if (NewController && NewController->IsA<APlayerController>())
	{
		// IMMUTABLE: no character other than Will is ever playable.
		UE_LOG(LogWillpower, Error, TEXT("RELEASE-BLOCKING: player controller attempted to possess Grace. Refused."));
		return;
	}
	Super::PossessedBy(NewController);
}

void AGraceCompanion::AttachCarried(AWillCharacter* Will)
{
	if (!Will) { return; }
	bCarried = true;
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttachToComponent(Will->GetMesh(),
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		TEXT("CarrySocket")); // socket defined on the Will proxy/production skeleton
	UE_LOG(LogWillpower, Log, TEXT("Grace: carried"));
}

void AGraceCompanion::DetachCarried()
{
	bCarried = false;
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	UE_LOG(LogWillpower, Log, TEXT("Grace: set down"));
}

void AGraceCompanion::GiveTiger()
{
	bHasTiger = true;
	if (UWorld* World = GetWorld())
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			if (UWillCanonStateSubsystem* Canon = GI->GetSubsystem<UWillCanonStateSubsystem>())
			{
				Canon->SetFlag(TEXT("CE_C01_TIGER_CARRIED"), true);
			}
		}
	}
	UE_LOG(LogWillpower, Log, TEXT("Grace: tiger in hand (protected object — never absent from here on)"));
}

void AGraceCompanion::ScriptedTigerTransfer(bool bToGrace)
{
	// Only the two canonical scripted moments call this (sequence event tracks).
	bHasTiger = bToGrace;
	UE_LOG(LogWillpower, Log, TEXT("Grace: scripted tiger transfer -> %s"), bToGrace ? TEXT("Grace") : TEXT("world (scripted beat only)"));
}

void AGraceCompanion::SetVitality(EGraceVitality NewVitality)
{
	if (Vitality == NewVitality) { return; }
	Vitality = NewVitality;

	// Locomotion consequences; the curves themselves (stride falter, stop
	// latency) live on the follow AI / anim layer and read GetVitality().
	switch (Vitality)
	{
	case EGraceVitality::Normal:     GetCharacterMovement()->MaxWalkSpeed = 300.f; break;
	case EGraceVitality::Tired:      GetCharacterMovement()->MaxWalkSpeed = 240.f; break;
	case EGraceVitality::Declining:  GetCharacterMovement()->MaxWalkSpeed = 170.f; break;
	case EGraceVitality::Critical:   GetCharacterMovement()->DisableMovement();    break; // carried/laid only
	case EGraceVitality::Recovering: GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	                                 GetCharacterMovement()->MaxWalkSpeed = 140.f; break; // "I can walk" — three steps
	}
	UE_LOG(LogWillpower, Log, TEXT("Grace: vitality -> %d (scripted transition only)"), static_cast<int32>(Vitality));
}
