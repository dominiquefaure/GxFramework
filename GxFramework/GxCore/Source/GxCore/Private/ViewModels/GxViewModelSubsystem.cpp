// Copyright Dominique Faure. All Rights Reserved.

#include "ViewModels/GxViewModelSubsystem.h"
#include "ViewModels/GxViewModel.h"

//-----------------------------------------------------------------------------------------
UGxViewModel* UGxViewModelSubsystem::GetOrCreate(TSubclassOf<UGxViewModel> Class)
{
	if( Class == nullptr )
	{
		return nullptr;
	}

	if( Class->HasAnyClassFlags(CLASS_Abstract) )
	{
		return nullptr;
	}

	// The controller may already exist before PlayerControllerChanged was ever called.
	ULocalPlayer* Player	=	GetLocalPlayer();
	SetController( Player->GetPlayerController(Player->GetWorld()) );

	if( const TObjectPtr<UGxViewModel>* Found = ViewModels.Find(Class.Get()) )
	{
		return *Found;
	}

	// Create a new view
	UGxViewModel* ViewModel	=	NewObject<UGxViewModel>(this, Class);
	ViewModel->Initialize(Player);
	ViewModels.Add( Class.Get(), ViewModel );

	return ViewModel;
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxViewModelSubsystem::PlayerControllerChanged( APlayerController* NewPlayerController )
{
	Super::PlayerControllerChanged(NewPlayerController);
	SetController(NewPlayerController);
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxViewModelSubsystem::SetController( APlayerController* NewController )
{
	// if its the same, do nothing
	if ( NewController == PlayerController.Get() )
	{
		return;
	}

	if( APlayerController* Old = PlayerController.Get() )
	{
		Old->OnPossessedPawnChanged.RemoveDynamic( this, &ThisClass::HandlePawnChanged );
	}

	PlayerController = NewController;
	if( PlayerController != nullptr )
	{
		PlayerController->OnPossessedPawnChanged.AddUniqueDynamic( this, &ThisClass::HandlePawnChanged );
	}

	RebindAll();
}
//-----------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------
void UGxViewModelSubsystem::HandlePawnChanged( APawn* OldPawn, APawn* NewPawn )
{
	RebindAll();
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxViewModelSubsystem::RebindAll()
{
	for( const auto& Pair : ViewModels )
	{
		Pair.Value->Rebind();
	}
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxViewModelSubsystem::Deinitialize()
{
	SetController( nullptr );

	for( const auto& Pair : ViewModels )
	{
		Pair.Value->Shutdown();
	}
	ViewModels.Reset();

	Super::Deinitialize();
}
//-----------------------------------------------------------------------------------------
