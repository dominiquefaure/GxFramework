// Copyright Dominique Faure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GxInputCommand.generated.h"

/**
 * Base class for modular input commands.
 * Commands are executed on a target actor in response to input events.
 * This is an abstract base class meant to be subclassed for specific command implementations.
 */
UCLASS(Abstract, BlueprintType, EditInlineNew)
class GXINPUT_API UGxInputCommand : public UObject
{
	GENERATED_BODY()

public:

	/**
	 * Called when the command is executed on a target actor.
	 * Override in derived classes to implement specific behavior.
	 * @param Target The actor to execute the command on
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Commands")
	void OnExecuted(AActor* Target);

	virtual void OnExecuted_Implementation(AActor* Target) {}
};