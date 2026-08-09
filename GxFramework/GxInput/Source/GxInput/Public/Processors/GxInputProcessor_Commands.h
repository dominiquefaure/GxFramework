// Copyright Dominique Faure. All Rights Reserved.

#pragma once
#include "CoreMinimal.h"
#include "Processors/GxInputProcessor.h"
#include "EnhancedInputComponent.h"
#include "Commands/GxInputCommandMapping.h"

#include "GxInputProcessor_Commands.generated.h"

class UInputAction;
class UGxInputComponent;

/**
 * This processor allow to define a set of Commands to execute for a set of InputActions
 */
UCLASS()
class GXINPUT_API UGxInputProcessor_Commands : public UGxInputProcessor
{
	GENERATED_BODY()

public:

	UGxInputProcessor_Commands();


	/** DataAsset holding input action handlers and their associated commands */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UGxInputCommandMapping> InputSetting;


	/**
	 * Check if this processor manages a specific input action.
	 * Returns true if the input action is managed by this processor.
	 */
	virtual bool IsManagingInputAction(UInputAction* InInputAction) const override;


protected:

	virtual void OnRegister(UGxInputComponent* InputComponent) override;

private:

	void HandleInputAction(const FInputActionInstance& Instance, TObjectPtr<UGxInputActionCommands> InputHandler);

};