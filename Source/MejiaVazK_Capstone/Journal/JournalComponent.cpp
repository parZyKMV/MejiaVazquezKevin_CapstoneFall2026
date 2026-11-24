#include "Journal/JournalComponent.h"

#include "Cooking/CookingComponent.h"
#include "Data/RecipeData.h"

UJournalComponent::UJournalComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UJournalComponent::UnlockEntry(UJournalEntryData* Entry)
{
	if (!Entry || Discovered.Contains(Entry))
	{
		return false;
	}

	Discovered.Add(Entry);

	// Una nota de receta tambien ensena la receta.
	if (Entry->UnlocksRecipe)
	{
		if (const AActor* Owner = GetOwner())
		{
			if (UCookingComponent* Cooking = Owner->FindComponentByClass<UCookingComponent>())
			{
				Cooking->UnlockRecipe(Entry->UnlocksRecipe);
			}
		}
	}

	OnEntryUnlocked.Broadcast(Entry);
	return true;
}

TArray<UJournalEntryData*> UJournalComponent::GetEntriesByCategory(EJournalCategory Category) const
{
	TArray<UJournalEntryData*> Result;
	for (UJournalEntryData* Entry : Discovered)
	{
		if (Entry && Entry->Category == Category)
		{
			Result.Add(Entry);
		}
	}

	Result.StableSort([](const UJournalEntryData& A, const UJournalEntryData& B)
	{
		return A.SortOrder < B.SortOrder;
	});
	return Result;
}

int32 UJournalComponent::GetUnlockedCount(EJournalCategory Category) const
{
	int32 Count = 0;
	for (const UJournalEntryData* Entry : Discovered)
	{
		if (Entry && Entry->Category == Category)
		{
			++Count;
		}
	}
	return Count;
}

TArray<UJournalEntryData*> UJournalComponent::FilterUndiscovered(const TArray<UJournalEntryData*>& Pool) const
{
	TArray<UJournalEntryData*> Result;
	for (UJournalEntryData* Entry : Pool)
	{
		if (Entry && !Discovered.Contains(Entry))
		{
			Result.Add(Entry);
		}
	}
	return Result;
}
