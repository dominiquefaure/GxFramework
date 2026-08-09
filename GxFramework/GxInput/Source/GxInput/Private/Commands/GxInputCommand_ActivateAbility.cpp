// Copyright Dominique Faure. All Rights Reserved.

#include "Commands/GxInputCommand_ActivateAbility.h"
#include "AbilitySystemComponent.h"

//---------------------------------------------------------------------------------------------
void UGxInputCommand_ActivateAbility::OnExecuted_Implementation(AActor* Target)
{
	if (!Target || !AbilityToActivate)
	{
		UE_LOG(LogTemp, Warning, TEXT("GxInputCommand_ActivateAbility: Invalid Target or Ability"));
		return;
	}

	if (UAbilitySystemComponent* ASC = Target->FindComponentByClass<UAbilitySystemComponent>())
	{
		ASC->TryActivateAbilityByClass(AbilityToActivate);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GxInputCommand_ActivateAbility: No AbilitySystemComponent on Target"));
	}
}
//---------------------------------------------------------------------------------------------
