// Copyright Dominique Faure. All Rights Reserved.

#include "Processors/GxInputProcessor_Commands.h"
#include "GxInputComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"

#include "Commands/GxInputActionCommands.h"

//---------------------------------------------------------------------------------------------
UGxInputProcessor_Commands::UGxInputProcessor_Commands()
{
}
//---------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------
bool UGxInputProcessor_Commands::IsManagingInputAction(UInputAction* InInputAction) const
{
	return false;
}
//---------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------
void UGxInputProcessor_Commands::OnRegister(UGxInputComponent* InputComponent)
{
	Super::OnRegister(InputComponent);

	// GEt the enhanced input component.
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent->GetOwner()->FindComponentByClass<UInputComponent>());	
	if( EnhancedInput == nullptr)
	{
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
			UE_LOG(LogTemp, Warning, TEXT("UGxInputProcessor_Commands: InputHandler without InputAction defined."));
			continue;
		}

		// Bind the InputAction using a member function
		EnhancedInput->BindAction(InputAction, ETriggerEvent::Started, this, &UGxInputProcessor_Commands::HandleInputAction, InputHandler);
	}

}
//---------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------
void UGxInputProcessor_Commands::HandleInputAction(const FInputActionInstance& Instance, TObjectPtr<UGxInputActionCommands> InputHandler)
{
	if (!InputHandler)
	{
		return;
	}

	AActor* Owner = GetOwningActor();
	if (!Owner)
	{
		return;
	}

	InputHandler->ExecuteCommands(Owner);
}
//---------------------------------------------------------------------------------------------