// Copyright Ghostshock

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "AuraGameplayAbility.generated.h"

/**
 * Base gameplay ability for Aura: optional startup input tag, description API, and mana/cooldown helpers.
 * Subclasses (e.g. damage, projectile, beam) override description and add their own logic.
 */
UCLASS()
class AURA_API UAuraGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:

	// --- Input (used when ability is granted at startup; tree-granted abilities get slot at equip time) ---
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	FGameplayTag StartupInputTag;

	// --- Description strings for spell menu / tooltips ---
	virtual FString GetDescription(int32 Level);
	virtual FString GetNextLevelDescription(int32 Level);
	static FString GetLockedDescription(int32 Level);

protected:

	// --- Cost / cooldown from GE (used by description and ability logic) ---
	float GetManaCost(float InLevel = 1.f) const;
	float GetCooldown(float InLevel = 1.f) const;
	
};
