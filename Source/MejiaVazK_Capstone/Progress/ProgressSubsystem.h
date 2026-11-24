#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ProgressSubsystem.generated.h"

class UProgressSaveGame;

/**
 * Guarda el progreso del jugador (inventario, hechizos, recetas y Diario) FUERA del personaje,
 * en el GameInstance, que sobrevive al cambiar de mapa. Tambien lo puede escribir y leer del disco.
 *
 * Uso para pasar de mapa:
 *   antes de Open Level:        CapturePlayer(jugador)
 *   en BeginPlay del jugador:   RestorePlayer(jugador)   (si devuelve true, vienes de otro mapa)
 */
UCLASS()
class MEJIAVAZK_CAPSTONE_API UProgressSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Copia el progreso del jugador a la memoria. Reemplaza lo anterior. */
	UFUNCTION(BlueprintCallable, Category = "Progress")
	void CapturePlayer(AActor* Player);

	/** Aplica el progreso guardado al jugador. Devuelve false si no habia nada guardado. */
	UFUNCTION(BlueprintCallable, Category = "Progress")
	bool RestorePlayer(AActor* Player);

	UFUNCTION(BlueprintPure, Category = "Progress")
	bool HasSnapshot() const { return Snapshot != nullptr; }

	UFUNCTION(BlueprintCallable, Category = "Progress")
	void ClearSnapshot();

	/** Escribe el progreso en memoria al disco (para el guardado). */
	UFUNCTION(BlueprintCallable, Category = "Progress|Disk")
	bool SaveSnapshotToSlot(const FString& SlotName = TEXT("Slot1"));

	/** Lee el disco hacia la memoria. Despues, RestorePlayer lo aplica. */
	UFUNCTION(BlueprintCallable, Category = "Progress|Disk")
	bool LoadSlotIntoSnapshot(const FString& SlotName = TEXT("Slot1"));

	UFUNCTION(BlueprintPure, Category = "Progress|Disk")
	bool DoesSlotExist(const FString& SlotName = TEXT("Slot1")) const;

private:
	UPROPERTY()
	TObjectPtr<UProgressSaveGame> Snapshot;
};
