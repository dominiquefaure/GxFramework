// Copyright Dominique Faure. All Rights Reserved.

#include "Commands/GxInputCommand_SendGameplayEvent.h"
#include "AbilitySystemComponent.h"

//---------------------------------------------------------------------------------------------
void UGxInputCommand_SendGameplayEvent::OnExecuted_Implementation(AActor* Target)
{
	if (!Target)
	{
		UE_LOG(LogTemp, Warning, TEXT("GxInputCommand_SendGameplayEvent: Invalid Target"));
		return;
	}

	if (UAbilitySystemComponent* ASC = Target->FindComponentByClass<UAbilitySystemComponent>())
	{
		ASC->HandleGameplayEvent(EventTag, &EventData);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GxInputCommand_SendGameplayEvent: No AbilitySystemComponent on Target"));
	}
}
//---------------------------------------------------------------------------------------------