#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Data/ItemData.h"
#include "Data/SpellData.h"
#include "Data/RecipeData.h"
#include "Data/JournalEntryData.h"
#include "ProgressSaveGame.generated.h"

/** Un objeto del inventario guardado: que objeto y cuantos. */
USTRUCT(BlueprintType)
struct FSavedItemEntry
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Progress")
	TSoftObjectPtr<UItemData> Item;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Progress")
	int32 Count = 0;
};

/**
 * El progreso del jugador: lo que se guarda en disco y lo que se pasa de un mapa a otro.
 * Todo son referencias a Data Assets (no copias), asi que ocupa muy poco.
 * No guarda vida ni mana: al dormir o llegar a un mapa nuevo se recuperan.
 */
UCLASS()
class MEJIAVAZK_CAPSTONE_API UProgressSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Progress")
	TArray<FSavedItemEntry> Inventory;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Progress")
	TArray<TSoftObjectPtr<USpellData>> UnlockedSpells;

	/** Un elemento por espacio (teclas 1, 2 y 3). Un espacio vacio es una referencia nula. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Progress")
	TArray<TSoftObjectPtr<USpellData>> EquippedSpells;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Progress")
	TArray<TSoftObjectPtr<URecipeData>> KnownRecipes;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Progress")
	TArray<TSoftObjectPtr<UJournalEntryData>> Journal;
};
