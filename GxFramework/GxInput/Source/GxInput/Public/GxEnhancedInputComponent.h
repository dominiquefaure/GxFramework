// Copyright Dominique Faure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "Commands/GxInputCommandMapping.h"
#include "GxEnhancedInputComponent.generated.h"

class UGxInputActionCommands;

/**
 * Enhanced input component that manages input action handlers.
 * Binds input actions to their respective handlers and executes modular commands.
 * Automatically binds all input actions from the configured InputSetting on registration.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class GXINPUT_API UGxEnhancedInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:

	UGxEnhancedInputComponent();

	/** DataAsset holding input action handlers and their associated commands */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UGxInputCommandMapping> InputSetting;

	/**
	 * Bind all input actions from InputSetting to execute their commands on the owner actor.
	 */
	UFUNCTION(BlueprintCallable, Category = "Input")
	void BindInputActions();

protected:

	/**
	 * Internal handler bound to each input action.
	 * Executes the corresponding handler's commands on the owner actor.
	 * @param Instance The input action instance with trigger information
	 * @param InputHandler The handler containing the commands to execute
	 */
	void HandleInputAction(const FInputActionInstance& Instance, TObjectPtr<UGxInputActionCommands> InputHandler);

	virtual void OnRegister() override;
};