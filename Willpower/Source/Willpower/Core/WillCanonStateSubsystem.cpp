// NEW OUTPUT (Batch 1).
#include "Core/WillCanonStateSubsystem.h"
#include "Willpower.h"

namespace WillCanonFlags
{
	// Guard flags with timing invariants (canonauthority.md 3.3.10, 3.3.7).
	static const FName SynKnowsWill(TEXT("SYN_KNOWS_WILL"));          // may not be true before Chapter 5 escalation
	static const FName AccelerateUnlocked(TEXT("WILL_ACCELERATE"));   // may not be true before Kalamazoo (Chapter 9)
	static const FName Chapter05Reached(TEXT("CH_C05_REACHED"));
	static const FName Chapter09Done(TEXT("CE_C09_KALAMAZOO_DONE"));
}

void UWillCanonStateSubsystem::SetFlag(FName Flag, bool bValue)
{
	if (Flag.IsNone())
	{
		UE_LOG(LogWillpower, Warning, TEXT("CanonState: SetFlag called with None"));
		return;
	}
	if (!ValidateInvariant(Flag, bValue))
	{
		// Invariant violations are release-blocking defects: refuse the write.
		UE_LOG(LogWillpower, Error, TEXT("CanonState: REJECTED flag write %s=%d (canon invariant)"), *Flag.ToString(), bValue ? 1 : 0);
		return;
	}

	const bool bHad = ActiveFlags.Contains(Flag);
	if (bHad == bValue)
	{
		return; // no change
	}
	if (bValue) { ActiveFlags.Add(Flag); } else { ActiveFlags.Remove(Flag); }

	UE_LOG(LogWillpower, Log, TEXT("CanonState: %s = %s"), *Flag.ToString(), bValue ? TEXT("true") : TEXT("false"));
	OnCanonFlagChanged.Broadcast(Flag, bValue);
}

bool UWillCanonStateSubsystem::HasFlag(FName Flag) const
{
	return ActiveFlags.Contains(Flag);
}

bool UWillCanonStateSubsystem::HasAllFlags(const TArray<FName>& Flags) const
{
	for (const FName& F : Flags)
	{
		if (!F.IsNone() && !ActiveFlags.Contains(F))
		{
			return false;
		}
	}
	return true;
}

void UWillCanonStateSubsystem::RestoreFlags(const TSet<FName>& InFlags)
{
	ActiveFlags = InFlags;
	UE_LOG(LogWillpower, Log, TEXT("CanonState: restored %d flags from save"), ActiveFlags.Num());
}

bool UWillCanonStateSubsystem::ValidateInvariant(FName Flag, bool bValue) const
{
	if (!bValue)
	{
		return true; // clearing a flag never violates timing invariants
	}
	if (Flag == WillCanonFlags::SynKnowsWill && !ActiveFlags.Contains(WillCanonFlags::Chapter05Reached))
	{
		return false; // Syndicate must not know Will before Chapter 5 (3.3.10)
	}
	if (Flag == WillCanonFlags::AccelerateUnlocked && !ActiveFlags.Contains(WillCanonFlags::Chapter09Done))
	{
		return false; // Accelerate dormant until after Kalamazoo (3.3.7)
	}
	return true;
}
