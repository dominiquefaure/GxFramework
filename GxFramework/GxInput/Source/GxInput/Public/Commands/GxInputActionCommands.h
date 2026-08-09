// Copyright Dominique Faure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Commands/GxInputCommand.h"
#include "GxInputActionCommands.generated.h"

class UInputAction;

/**
 * Contains an array of modular commands to execute when an input action is triggered.
 */
UCLASS(BlueprintType, Blueprintable)
class GXINPUT_API UGxInputActionCommands : public UDataAsset
{
	GENERATED_BODY()

public:

	/** The input action this handler is bound to */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> InputAction;

	/** Instanced array of modular commands to execute on input action trigger */
	UPROPERTY(EditAnywhere, Instanced, BlueprintReadWrite, Category = "Commands")
	TArray<TObjectPtr<UGxInputCommand>> Commands;

	/**
	 * Execute all commands on the target actor.
	 * @param Target The actor to execute all commands on
	 */
	UFUNCTION(BlueprintCallable, Category = "Commands")
	void ExecuteCommands(AActor* Target);
};