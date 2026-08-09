// Copyright Dominique Faure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GxInputCommand.h"
#include "GxInputCommand_ActivateAbility.generated.h"

/**
 * Input command that activates a gameplay ability on the target actor.
 * Requires the target actor to have an AbilitySystemComponent.
 */
UCLASS(BlueprintType, EditInlineNew)
class GXINPUT_API UGxInputCommand_ActivateAbility : public UGxInputCommand
{
	GENERATED_BODY()

public:

	/** Gameplay ability class to activate */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability")
	TSubclassOf<UGameplayAbility> AbilityToActivate;

	virtual void OnExecuted_Implementation(AActor* Target) override;
};