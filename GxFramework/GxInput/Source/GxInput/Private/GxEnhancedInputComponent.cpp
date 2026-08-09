// Copyright Dominique Faure. All Rights Reserved.

#include "GxEnhancedInputComponent.h"
#include "Commands/GxInputActionCommands.h"
#include "GameFramework/Actor.h"
#include "InputAction.h"

//---------------------------------------------------------------------------------------------
UGxEnhancedInputComponent::UGxEnhancedInputComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}
//---------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------
void UGxEnhancedInputComponent::OnRegister()
{
	Super::OnRegister();
	BindInputActions();
}
//---------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------
void UGxEnhancedInputComponent::BindInputActions()
{
	if (!InputSetting)
	{
		UE_LOG(LogTemp, Warning, TEXT("GxEnhancedInputComponent: No InputSetting assigned."));
		return;
	}

	AActor* Owner = GetOwner();
	if (!Owner)
	{
		UE_LOG(LogTemp, Warning, TEXT("GxEnhancedInputComponent: No Owner Actor."));
		return;
	}

	// Iterate through all input handlers and bind their input actions
	for (const TObjectPtr<UGxInputActionCommands>& InputHandler : InputSetting->InputHandlers)
	{
		if (!InputHandler)
		{
			continue;
		}

		UInputAction* InputAction = InputHandler->InputAction;
		if (!InputAction)
		{
			UE_LOG(LogTemp, Warning, TEXT("GxEnhancedInputComponent: InputHandler missing InputAction."));
			continue;
		}

		// Bind the InputAction using a member function
		BindAction(InputAction, ETriggerEvent::Started, this, &UGxEnhancedInputComponent::HandleInputAction, InputHandler);
	}
}
//---------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------
void UGxEnhancedInputComponent::HandleInputAction(const FInputActionInstance& Instance, TObjectPtr<UGxInputActionCommands> InputHandler)
{
	if (!InputHandler)
	{
		return;
	}

	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	InputHandler->ExecuteCommands(Owner);
}
//---------------------------------------------------------------------------------------------