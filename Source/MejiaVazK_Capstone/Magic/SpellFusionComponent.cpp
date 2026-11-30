#include "Magic/SpellFusionComponent.h"

#include "Data/SpellData.h"
#include "Data/SpellFusionData.h"
#include "Inventory/InventoryComponent.h"
#include "Magic/SpellComponent.h"

USpellFusionComponent::USpellFusionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

USpellFusionData* USpellFusionComponent::FindFusion(const USpellData* A, const USpellData* B) const
{
	if (!A || !B)
	{
		return nullptr;
	}

	for (USpellFusionData* Fusion : Fusions)
	{
		if (Fusion && Fusion->ResultSpell && Fusion->Matches(A, B))
		{
			return Fusion;
		}
	}
	return nullptr;
}

EFuseResult USpellFusionComponent::CheckFuse(const USpellData* A, const USpellData* B) const
{
	if (!A || !B)
	{
		return EFuseResult::Invalid;
	}

	if (A == B)
	{
		return EFuseResult::SameSpell;
	}

	const AActor* Owner = GetOwner();
	const USpellComponent* Spells = Owner ? Owner->FindComponentByClass<USpellComponent>() : nullptr;
	const UInventoryComponent* Inventory = Owner ? Owner->FindComponentByClass<UInventoryComponent>() : nullptr;
	if (!Spells || !Inventory)
	{
		return EFuseResult::NoComponents;
	}

	if (Spells->IsCasting())
	{
		return EFuseResult::Busy;
	}

	if (!Spells->IsSpellUnlocked(A) || !Spells->IsSpellUnlocked(B))
	{
		return EFuseResult::NotUnlocked;
	}

	const USpellFusionData* Fusion = FindFusion(A, B);
	if (!Fusion)
	{
		return EFuseResult::NoRecipe;
	}

	if (Spells->IsSpellUnlocked(Fusion->ResultSpell))
	{
		return EFuseResult::AlreadyKnown;
	}

	if (Fusion->CostItem && !Inventory->HasItem(Fusion->CostItem, Fusion->CostCount))
	{
		return EFuseResult::MissingCost;
	}

	return EFuseResult::Success;
}

EFuseResult USpellFusionComponent::Fuse(USpellData* A, USpellData* B)
{
	const EFuseResult Check = CheckFuse(A, B);
	if (Check != EFuseResult::Success)
	{
		OnFuseFailed.Broadcast(Check);
		return Check;
	}

	AActor* Owner = GetOwner();
	USpellComponent* Spells = Owner->FindComponentByClass<USpellComponent>();
	UInventoryComponent* Inventory = Owner->FindComponentByClass<UInventoryComponent>();
	const USpellFusionData* Fusion = FindFusion(A, B);

	if (Fusion->CostItem)
	{
		Inventory->RemoveItem(Fusion->CostItem, Fusion->CostCount);
	}

	// Si la fusion consume los hechizos, se sacan de los espacios y de la lista de desbloqueados.
	if (Fusion->bConsumesSpells)
	{
		for (int32 i = 0; i < USpellComponent::NumSlots; ++i)
		{
			const USpellData* Equipped = Spells->GetEquippedSpell(i);
			if (Equipped == A || Equipped == B)
			{
				Spells->UnequipSlot(i);
			}
		}
		Spells->UnlockedSpells.Remove(A);
		Spells->UnlockedSpells.Remove(B);
	}

	// Desbloquea el nuevo; si hay un espacio libre (por ejemplo, el que dejaron A o B), se equipa solo.
	USpellData* Result = Fusion->ResultSpell;
	Spells->UnlockSpell(Result);

	OnSpellsFused.Broadcast(A, B, Result);
	return EFuseResult::Success;
}
