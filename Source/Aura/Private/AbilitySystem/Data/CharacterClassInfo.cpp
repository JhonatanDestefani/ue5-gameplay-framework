// Copyright Ghostshock


#include "AbilitySystem/Data/CharacterClassInfo.h"

#include "Widgets/Text/ISlateEditableTextWidget.h"

FCharacterClassDefaultInfo UCharacterClassInfo::GetClassDefaultInfo(ECharacterClass CharacterClass)
{
	return CharacterClassInformation.FindChecked(CharacterClass);
}
