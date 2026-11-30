#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpellFusionComponent.generated.h"

class USpellData;
class USpellFusionData;

UENUM(BlueprintType)
enum class EFuseResult : uint8
{
	Success UMETA(DisplayName = "Success"),
	Invalid UMETA(DisplayName = "Invalid"),
	SameSpell UMETA(DisplayName = "Same Spell"),
	NotUnlocked UMETA(DisplayName = "Not Unlocked"),
	NoRecipe UMETA(DisplayName = "No Recipe"),
	AlreadyKnown UMETA(DisplayName = "Already Known"),
	MissingCost UMETA(DisplayName = "Missing Cost"),
	Busy UMETA(DisplayName = "Busy"),
	NoComponents UMETA(DisplayName = "No Components")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnSpellsFusedSignature, USpellData*, SpellA, USpellData*, SpellB, USpellData*, Result);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFuseFailedSignature, EFuseResult, Reason);

/**
 * Fusion de hechizos del jugador (se usa en la Mesa Magica).
 *
 * - Fusions: las fusiones que existen en el juego (Data Assets).
 * - Fuse(A, B) comprueba, cobra el costo, desbloquea el hechizo nuevo (se equipa solo si hay un espacio libre)
 *   y, si la fusion lo pide, quita A y B.
 * - Nunca gasta nada si algo falla.
 */
UCLASS(ClassGroup = (Magic), meta = (BlueprintSpawnableComponent))
class MEJIAVAZK_CAPSTONE_API USpellFusionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USpellFusionComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fusion")
	TArray<TObjectPtr<USpellFusionData>> Fusions;

	UPROPERTY(BlueprintAssignable, Category = "Fusion|Events")
	FOnSpellsFusedSignature OnSpellsFused;

	UPROPERTY(BlueprintAssignable, Category = "Fusion|Events")
	FOnFuseFailedSignature OnFuseFailed;

	/** La fusion que existe para este par de hechizos (en cualquier orden), o nulo. */
	UFUNCTION(BlueprintPure, Category = "Fusion")
	USpellFusionData* FindFusion(const USpellData* A, const USpellData* B) const;

	/** Dice si se podria fusionar ahora mismo (Success) o por que no. No gasta nada. */
	UFUNCTION(BlueprintPure, Category = "Fusion")
	EFuseResult CheckFuse(const USpellData* A, const USpellData* B) const;

	UFUNCTION(BlueprintCallable, Category = "Fusion")
	EFuseResult Fuse(USpellData* A, USpellData* B);
};
