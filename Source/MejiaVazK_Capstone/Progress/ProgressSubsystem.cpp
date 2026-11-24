#include "Progress/ProgressSubsystem.h"

#include "Progress/ProgressSaveGame.h"
#include "Cooking/CookingComponent.h"
#include "Data/ItemData.h"
#include "Data/JournalEntryData.h"
#include "Data/RecipeData.h"
#include "Data/SpellData.h"
#include "Inventory/InventoryComponent.h"
#include "Journal/JournalComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Magic/SpellComponent.h"

void UProgressSubsystem::CapturePlayer(AActor* Player)
{
	if (!Player)
	{
		return;
	}

	UProgressSaveGame* Data = NewObject<UProgressSaveGame>(this);

	if (const UInventoryComponent* Inventory = Player->FindComponentByClass<UInventoryComponent>())
	{
		for (const FInventoryEntry& Entry : Inventory->GetAllEntries())
		{
			if (Entry.Item && Entry.Count > 0)
			{
				FSavedItemEntry Saved;
				Saved.Item = Entry.Item;
				Saved.Count = Entry.Count;
				Data->Inventory.Add(Saved);
			}
		}
	}

	if (const USpellComponent* Spells = Player->FindComponentByClass<USpellComponent>())
	{
		for (USpellData* Spell : Spells->UnlockedSpells)
		{
			if (Spell)
			{
				Data->UnlockedSpells.Add(Spell);
			}
		}

		for (int32 i = 0; i < USpellComponent::NumSlots; ++i)
		{
			USpellData* Spell = Spells->GetEquippedSpell(i);
			Data->EquippedSpells.Add(Spell);
		}
	}

	if (const UCookingComponent* Cooking = Player->FindComponentByClass<UCookingComponent>())
	{
		for (URecipeData* Recipe : Cooking->KnownRecipes)
		{
			if (Recipe)
			{
				Data->KnownRecipes.Add(Recipe);
			}
		}
	}

	if (const UJournalComponent* Journal = Player->FindComponentByClass<UJournalComponent>())
	{
		for (UJournalEntryData* Entry : Journal->Discovered)
		{
			if (Entry)
			{
				Data->Journal.Add(Entry);
			}
		}
	}

	Snapshot = Data;
}

bool UProgressSubsystem::RestorePlayer(AActor* Player)
{
	if (!Player || !Snapshot)
	{
		return false;
	}

	if (UInventoryComponent* Inventory = Player->FindComponentByClass<UInventoryComponent>())
	{
		TArray<FInventoryEntry> Entries;
		for (const FSavedItemEntry& Saved : Snapshot->Inventory)
		{
			if (UItemData* Item = Saved.Item.LoadSynchronous())
			{
				FInventoryEntry& Entry = Entries.AddDefaulted_GetRef();
				Entry.Item = Item;
				Entry.Count = Saved.Count;
			}
		}
		Inventory->RestoreEntries(Entries);
	}

	if (USpellComponent* Spells = Player->FindComponentByClass<USpellComponent>())
	{
		// Vacia lo que traiga el Blueprint por defecto y reconstruye.
		for (int32 i = 0; i < USpellComponent::NumSlots; ++i)
		{
			Spells->UnequipSlot(i);
		}
		Spells->UnlockedSpells.Reset();

		for (const TSoftObjectPtr<USpellData>& Saved : Snapshot->UnlockedSpells)
		{
			if (USpellData* Spell = Saved.LoadSynchronous())
			{
				Spells->UnlockedSpells.AddUnique(Spell);
			}
		}

		for (int32 i = 0; i < Snapshot->EquippedSpells.Num() && i < USpellComponent::NumSlots; ++i)
		{
			if (USpellData* Spell = Snapshot->EquippedSpells[i].LoadSynchronous())
			{
				Spells->UnlockedSpells.AddUnique(Spell);
				Spells->EquipSpell(i, Spell);
			}
		}
	}

	if (UCookingComponent* Cooking = Player->FindComponentByClass<UCookingComponent>())
	{
		Cooking->KnownRecipes.Reset();
		for (const TSoftObjectPtr<URecipeData>& Saved : Snapshot->KnownRecipes)
		{
			if (URecipeData* Recipe = Saved.LoadSynchronous())
			{
				Cooking->KnownRecipes.AddUnique(Recipe);
			}
		}
	}

	if (UJournalComponent* Journal = Player->FindComponentByClass<UJournalComponent>())
	{
		Journal->Discovered.Reset();
		for (const TSoftObjectPtr<UJournalEntryData>& Saved : Snapshot->Journal)
		{
			if (UJournalEntryData* Entry = Saved.LoadSynchronous())
			{
				Journal->Discovered.AddUnique(Entry);
			}
		}
	}

	return true;
}

void UProgressSubsystem::ClearSnapshot()
{
	Snapshot = nullptr;
}

bool UProgressSubsystem::SaveSnapshotToSlot(const FString& SlotName)
{
	return Snapshot && UGameplayStatics::SaveGameToSlot(Snapshot, SlotName, 0);
}

bool UProgressSubsystem::LoadSlotIntoSnapshot(const FString& SlotName)
{
	if (!UGameplayStatics::DoesSaveGameExist(SlotName, 0))
	{
		return false;
	}

	if (UProgressSaveGame* Loaded = Cast<UProgressSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0)))
	{
		Snapshot = Loaded;
		return true;
	}
	return false;
}

bool UProgressSubsystem::DoesSlotExist(const FString& SlotName) const
{
	return UGameplayStatics::DoesSaveGameExist(SlotName, 0);
}
