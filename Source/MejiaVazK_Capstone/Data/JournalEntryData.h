#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "JournalEntryData.generated.h"

class URecipeData;

UENUM(BlueprintType)
enum class EJournalCategory : uint8
{
	Story UMETA(DisplayName = "Story"),
	Recipe UMETA(DisplayName = "Recipe Note")
};

/**
 * Una entrada del Diario: un fragmento de historia o una nota de receta.
 * Se crea como Data Asset, sin codigo. Si UnlocksRecipe tiene valor, al descubrirla
 * el jugador tambien aprende esa receta.
 */
UCLASS(BlueprintType)
class MEJIAVAZK_CAPSTONE_API UJournalEntryData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Journal")
	FText Title;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Journal", meta = (MultiLine = true))
	FText Body;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Journal")
	EJournalCategory Category = EJournalCategory::Story;

	/** Orden en el Diario (menor = primero). Las entradas con el mismo valor quedan en orden de descubrimiento. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Journal")
	int32 SortOrder = 0;

	/** Opcional: receta que se aprende al encontrar esta entrada. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Journal")
	TObjectPtr<URecipeData> UnlocksRecipe = nullptr;
};
