// Copyright Dominique Faure. All Rights Reserved.

#include "GxInputComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "UObject/UObjectGlobals.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"

#include "Processors/GxInputProcessor.h"

//-----------------------------------------------------------------------------------------
UGxInputComponent::UGxInputComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	ActiveInputConfig = nullptr;
}
//-----------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------
void UGxInputComponent::BeginPlay()
{
	Super::BeginPlay();

	if (DefaultInputConfig != nullptr)
	{
		AddInputConfig(DefaultInputConfig);
	}
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxInputComponent::AddInputConfig( UGxInputConfig* InputConfig )
{
	if( InputConfig == nullptr )
	{
		return;
	}

	// we don't register twice the same input config.
	if( GetInputConfigHandle( InputConfig ) != nullptr )
	{
		return;
	}

	// We add input only to the Player.
	APawn* OwnerPawn = Cast<APawn>( GetOwner() );
	if( OwnerPawn == nullptr )
	{
		return;
	}


	FGxInputConfigHandle NewHandle;
	NewHandle.InputConfig	=	InputConfig;

	// if there is an inputmapping context defined add it
	if( InputConfig->InputMappingContext != nullptr )
	{
		if( APlayerController* PC = Cast<APlayerController>( OwnerPawn->GetController() ) )
		{
			if( UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>( PC->GetLocalPlayer() ) )
			{
				Subsystem->AddMappingContext( InputConfig->InputMappingContext, 0 );
			}
		}
	}

	for (UGxInputProcessor* Processor : InputConfig->InputProcessors)
	{
		if( Processor != nullptr )
		{
			UGxInputProcessor* NewProcessor = DuplicateObject<UGxInputProcessor>(Processor, this);
			NewProcessor->OnRegister(this);
			NewHandle.InstancedInputProcessors.Add(NewProcessor);
		}
	}

	// register the handle
	InputConfigHandles.Add( NewHandle );
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxInputComponent::RemoveInputConfig( UGxInputConfig* InputConfig )
{
	FGxInputConfigHandle* Handle = GetInputConfigHandle( InputConfig );

	if( Handle != nullptr )
	{
		for (UGxInputProcessor* Processor : Handle->InstancedInputProcessors)
		{
			if( Processor != nullptr )
			{
				Processor->OnUnregister();
			}
		}
		Handle->InstancedInputProcessors.Empty();

		//InputConfigHandles.Remove( *Handle );

		int Index	=	GetInputConfigHandleIndex( InputConfig );
		InputConfigHandles.RemoveAt( Index );
	}
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
int UGxInputComponent::GetInputConfigHandleIndex( UGxInputConfig* InputConfig )
{
	for( int i = 0; i < InputConfigHandles.Num(); ++i )
	{
		if( InputConfigHandles[i].InputConfig == InputConfig )
		{
			return i;
		}
	}
	return -1;
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
FGxInputConfigHandle* UGxInputComponent::GetInputConfigHandle( UGxInputConfig* InputConfig )
{
	for( FGxInputConfigHandle& Handle : InputConfigHandles )
	{
		if( Handle.InputConfig == InputConfig )
		{
			return &Handle;
		}
	}
	return nullptr;
}
//-----------------------------------------------------------------------------------------

