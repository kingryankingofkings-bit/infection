// NEW OUTPUT (Batch 2).
#include "Combat/WillCombatComponent.h"
#include "Character/WillMutationComponent.h"
#include "Engine/DamageEvents.h"
#include "GameFramework/Character.h"
#include "Willpower.h"

namespace WillCombatTags
{
	// Actors carrying this tag can never be struck (Grace, Arthur, civilians in canon-safe scenes).
	static const FName Protected(TEXT("Willpower.Combat.Protected"));
	// Story-named targets whose deaths are canonical: they floor at 1 HP and hand off to a finisher.
	static const FName NamedTarget(TEXT("Willpower.Combat.NamedTarget"));
}

void UWillCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	// Disabled by default: scene rows opt IN to combat (manuscript fights only).
	bCombatEnabled = false;
}

void UWillCombatComponent::SetCombatEnabled(bool bEnabled)
{
	bCombatEnabled = bEnabled;
	bStriking = false;
	UE_LOG(LogWillpower, Log, TEXT("Combat: %s"), bEnabled ? TEXT("enabled") : TEXT("disabled"));
}

bool UWillCombatComponent::StrikeAllowed(EWillStrike Strike) const
{
	if (!bCombatEnabled || bStriking) { return false; }
	if (Strike != EWillStrike::Heavy) { return true; }
	// Heavy strikes are Behemoth-gated (C06 eruption, BEAT-C06-0060 onward).
	if (const AActor* Owner = GetOwner())
	{
		if (const UWillMutationComponent* Mutation = Owner->FindComponentByClass<UWillMutationComponent>())
		{
			return Mutation->GetState() >= EWillMutationState::Behemoth_Expressed;
		}
	}
	return false;
}

float UWillCombatComponent::DamageFor(EWillStrike Strike) const
{
	switch (Strike)
	{
	case EWillStrike::Jab:   return JabDamage;
	case EWillStrike::Cross: return CrossDamage;
	case EWillStrike::Heavy: return HeavyDamage;
	default:                 return 0.f;
	}
}

bool UWillCombatComponent::ResolveStrikeTarget(AActor*& OutTarget) const
{
	OutTarget = nullptr;
	const ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	if (!OwnerChar) { return false; }

	const FVector Start = OwnerChar->GetActorLocation();
	const FVector End = Start + OwnerChar->GetActorForwardVector() * StrikeReach;
	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(WillStrike), false, OwnerChar);
	const bool bHit = OwnerChar->GetWorld()->SweepSingleByChannel(
		Hit, Start, End, FQuat::Identity, ECC_Pawn,
		FCollisionShape::MakeSphere(45.f), Params);
	if (!bHit || !Hit.GetActor()) { return false; }
	if (Hit.GetActor()->ActorHasTag(WillCombatTags::Protected))
	{
		// Friendly exclusion is structural: Will cannot strike Grace/Arthur even by aiming at them.
		return false;
	}
	OutTarget = Hit.GetActor();
	return true;
}

void UWillCombatComponent::RequestStrike(EWillStrike Strike)
{
	if (!StrikeAllowed(Strike)) { return; }

	AActor* Target = nullptr;
	bStriking = true; // cleared by the strike montage's AnimNotify (BP) -> SetCombatEnabled keeps state sane on scene exit
	if (!ResolveStrikeTarget(Target))
	{
		return; // whiff: montage still plays; no damage event
	}

	const float Damage = DamageFor(Strike);
	if (Target->ActorHasTag(WillCombatTags::NamedTarget))
	{
		// Canonical kill path: never let free damage finish a story-named target.
		// The AI's damage handler floors at 1 HP; at the floor we hand off.
		const float Applied = Target->TakeDamage(Damage, FDamageEvent(), nullptr, GetOwner());
		if (Applied <= 0.f)
		{
			UE_LOG(LogWillpower, Log, TEXT("Combat: finisher handoff -> %s"), *Target->GetName());
			OnFinisherRequested.Broadcast(Target);
		}
		return;
	}

	// Unnamed targets (mindscape horde) may die in free combat.
	const float Remaining = Target->TakeDamage(Damage, FDamageEvent(), nullptr, GetOwner());
	if (Remaining <= 0.f)
	{
		OnCombatTargetKilled.Broadcast(Target);
	}
}

void UWillCombatComponent::RequestDodge(FVector2D InputDirection)
{
	if (!bCombatEnabled || bStriking) { return; }
	// Dodge is a root-motion slip montage selected by direction in BP_WillCharacter.
	// From Sensation_Loss_1 (C04) the Weaver assist widens the i-frame window
	// (pre-conscious reaction, BEAT-C04-0260/0270); the assist is defensive only.
	UE_LOG(LogWillpower, Verbose, TEXT("Combat: dodge (%f, %f)"), InputDirection.X, InputDirection.Y);
}
