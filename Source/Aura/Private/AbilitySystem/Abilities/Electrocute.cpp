// Copyright GhostShock


#include "AbilitySystem/Abilities/Electrocute.h"

FString UElectrocute::GetDescription(int32 Level)
{
	const int32 SpellDamage = Damage.GetValueAtLevel(Level);
	const float ManaCost = FMath::Abs(GetManaCost(Level));
	const float Cooldown = GetCooldown(Level);
	if(Level == 1)
	{
		return FString::Printf(TEXT(
			// Title
			"<Title>ELECTROCUTE</>\n\n"
			
			//Details
			
			"<Small>Level: </><Level>%d</>\n"
			"<Small>ManaCost: </><ManaCost>%.1f</>\n"
			"<Small>Cooldown: </><Cooldown>%.1f</>\n\n"

			//Description
			"<Default>Emits a beam of lighning, Connecting with the target, Reatedly Causing: "
			"</><Damage>%d</><Default> lightning damage with a chance to stun </>"
			"\n\n"),
			Level,
			ManaCost,
			Cooldown,
			SpellDamage);
	}
	else
	{
		return FString::Printf(TEXT(
		// Title
		"<Title>ELECTROCUTE</>\n\n"
			
		//Details
			
		"<Small>Level: </><Level>%d</>\n"
		"<Small>ManaCost: </><ManaCost>%.1f</>\n"
		"<Small>Cooldown: </><Cooldown>%.1f</>\n\n"

		//Description
		"<Default>Emits a beam of lighning, propagating to %d Additional targets nearby causing : , "
		"</><Damage>%d</><Default> lightning damage with a chance to stun </>"
		"\n\n"),
		Level,
		ManaCost,
		Cooldown,
		FMath::Min(Level,MaxNumShockTargets - 1),
		SpellDamage);
	}
}


FString UElectrocute::GetNextLevelDescription(int32 Level)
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
		"<Default>Emits a beam of lighning, propagating to %d Additional targets nearby causing : , "
		"</><Damage>%d</><Default> lightning damage with a chance to stun </>"
		"\n\n"),
		Level,
		ManaCost,
		Cooldown,	
		FMath::Min(Level,MaxNumShockTargets - 1),
		SpellDamage);
	}
}