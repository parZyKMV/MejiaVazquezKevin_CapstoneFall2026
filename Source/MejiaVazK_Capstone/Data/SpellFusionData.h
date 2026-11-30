#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Data/ItemData.h"
#include "Data/SpellData.h"
#include "SpellFusionData.generated.h"

/**
 * Una fusion: dos hechizos concretos que, en la mesa magica, crean un hechizo nuevo.
 * Se crea como Data Asset, sin codigo (igual que una receta de cocina).
 * El orden de A y B no importa. ResultSpell es un SpellData normal, con su propio proyectil.
 */
UCLASS(BlueprintType)
class MEJIAVAZK_CAPSTONE_API USpellFusionData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fusion")
	TObjectPtr<USpellData> SpellA;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fusion")
	TObjectPtr<USpellData> SpellB;

	/** Hechizo nuevo que se obtiene. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fusion")
	TObjectPtr<USpellData> ResultSpell;

	/** Objeto que cuesta fusionar (por ejemplo, una esencia). Vacio = gratis. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fusion|Cost")
	TObjectPtr<UItemData> CostItem;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fusion|Cost", meta = (ClampMin = "1"))
	int32 CostCount = 1;

	/** Si esta marcado, A y B se pierden al fusionar. Por defecto se conservan. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fusion")
	bool bConsumesSpells = false;

	bool Matches(const USpellData* A, const USpellData* B) const
	{
		return A && B && ((SpellA == A && SpellB == B) || (SpellA == B && SpellB == A));
	}
};
