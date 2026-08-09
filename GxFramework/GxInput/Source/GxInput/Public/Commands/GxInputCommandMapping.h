// Copyright Dominique Faure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GxInputActionCommands.h"
#include "GxInputCommandMapping.generated.h"

/**
 * Data asset containing a list of InputAction and the Commands to exectute when triggered.
 */
UCLASS(BlueprintType)
class GXINPUT_API UGxInputCommandMapping : public UDataAsset
{
	GENERATED_BODY()

public:

	/** List of input action handlers to execute (can be shared across multiple settings) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TArray<TObjectPtr<UGxInputActionCommands>> InputHandlers;
};