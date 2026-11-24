#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/JournalEntryData.h"
#include "JournalComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnJournalEntryUnlockedSignature, UJournalEntryData*, Entry);

/**
 * Diario del jugador.
 *
 * - Guarda las entradas descubiertas (historia y notas de receta), en orden de descubrimiento.
 * - UnlockEntry() la agrega y, si la entrada ensena una receta, llama a UnlockRecipe del CookingComponent del dueno.
 * - Descubrir dos veces la misma entrada no hace nada (devuelve false).
 */
UCLASS(ClassGroup = (Journal), meta = (BlueprintSpawnableComponent))
class MEJIAVAZK_CAPSTONE_API UJournalComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UJournalComponent();

	/** Entradas descubiertas, en orden de descubrimiento. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Journal")
	TArray<TObjectPtr<UJournalEntryData>> Discovered;

	UPROPERTY(BlueprintAssignable, Category = "Journal|Events")
	FOnJournalEntryUnlockedSignature OnEntryUnlocked;

	/** Descubre una entrada. Devuelve false si ya estaba descubierta o es nula. */
	UFUNCTION(BlueprintCallable, Category = "Journal")
	bool UnlockEntry(UJournalEntryData* Entry);

	UFUNCTION(BlueprintPure, Category = "Journal")
	bool IsEntryUnlocked(const UJournalEntryData* Entry) const { return Discovered.Contains(Entry); }

	/** Entradas descubiertas de una categoria, ordenadas por SortOrder. */
	UFUNCTION(BlueprintPure, Category = "Journal")
	TArray<UJournalEntryData*> GetEntriesByCategory(EJournalCategory Category) const;

	UFUNCTION(BlueprintPure, Category = "Journal")
	int32 GetUnlockedCount(EJournalCategory Category) const;

	/** Devuelve solo las entradas de la lista que aun no se descubren (sirve para colocar notas nuevas en la mazmorra). */
	UFUNCTION(BlueprintPure, Category = "Journal")
	TArray<UJournalEntryData*> FilterUndiscovered(const TArray<UJournalEntryData*>& Pool) const;
};
