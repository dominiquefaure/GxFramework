// Copyright Dominique Faure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Abilities/GameplayAbility.h"
#include "GxInputCommand.h"
#include "GxInputCommand_SendGameplayEvent.generated.h"

/**
 * Input command that sends a gameplay event to the target actor's AbilitySystemComponent.
 * Useful for triggering abilities or effects based on gameplay tags and event data.
 */
UCLASS(BlueprintType, EditInlineNew)
class GXINPUT_API UGxInputCommand_SendGameplayEvent : public UGxInputCommand
{
	GENERATED_BODY()

public:

	/** Gameplay tag identifying the event to send */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event")
	FGameplayTag EventTag;

	/** Data to send with the gameplay event */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event")
	FGameplayEventData EventData;

	virtual void OnExecuted_Implementation(AActor* Target) override;
};