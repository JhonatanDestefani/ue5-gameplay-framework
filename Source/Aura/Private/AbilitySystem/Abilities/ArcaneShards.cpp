// Copyright GhostShock
// Arcane Shards: description text and level/cost/cooldown for UI. Spawn logic is in Blueprint.

#include "AbilitySystem/Abilities/ArcaneShards.h"

// --- Description strings (level 1 vs next level, formatted for spell menu) ---
FString UArcaneShards::GetDescription(int32 Level)
{
	const int32 SpellDamage = Damage.GetValueAtLevel(Level);
	const float ManaCost = FMath::Abs(GetManaCost(Level));
	const float Cooldown = GetCooldown(Level);
	if(Level == 1)
	{
		return FString::Printf(TEXT(
			// Title
			"<Title>ARCANE SHARDS</>\n\n"
			
			//Details
			
			"<Small>Level: </><Level>%d</>\n"
			"<Small>ManaCost: </><ManaCost>%.1f</>\n"
			"<Small>Cooldown: </><Cooldown>%.1f</>\n\n"

			//Description
			"<Default>Summon Crystal Shards from Arcane Energy "
			"causing radial Arcane damage of : "
			"</><Damage>%d</><Default>Arcane Damage at crystal origin</>"
			"\n\n"),
			Level,
			ManaCost,
			Cooldown,
			SpellDamage );
	}
	else
	{
		return FString::Printf(TEXT(
	// Title
	"<Title>NEXT LEVEL</>\n\n"
			
	//Details
			
	"<Small>Level: </><Level>%d</>\n"
	"<Small>ManaCost: </><ManaCost>%.1f</>\n"
	"<Small>Cooldown: </><Cooldown>%.1f</>\n\n"

	//Description
	"<Default>Summon %d Crystal Shards From Arcane Energy, "
	"causing radial Arcane damage of : "
	"</><Damage>%d</><Default> Arcane Damage at crystal origin</>"
	"\n\n"),
	Level,
	ManaCost,
	Cooldown,
	FMath::Min(Level,MaxNumShards),
	SpellDamage);
	}
}

FString UArcaneShards::GetNextLevelDescription(int32 Level)
{
	
	const int32 SpellDamage = Damage.GetValueAtLevel(Level);
	const float ManaCost = FMath::Abs(GetManaCost(Level));
	const float Cooldown = GetCooldown(Level);
	if(Level > MaxLevel)
	{
		return FString::Printf(TEXT(
	// Title
	"<Title>MAX LEVEL</>\n\n"));
	}
	else
	{
		return FString::Printf(TEXT(
		// Title
		"<Title>NEXT LEVEL</>\n\n"
				
		//Details
					
		"<Small>Level: </><Level>%d</>\n"
		"<Small>ManaCost: </><ManaCost>%.1f</>\n"
		"<Small>Cooldown: </><Cooldown>%.1f</>\n\n"

		//Description
		"<Default>Summon %d Crystal Shards From Arcane Energy, "
		"causing radial Arcane damage of : "
		"</><Damage>%d</><Default> Arcane Damage at crystal origin</>"
		"\n\n"),
		Level,
		ManaCost,
		Cooldown,
		FMath::Min(Level,MaxNumShards),
		SpellDamage);
	}
}
