// Copyright Dominique Faure. All Rights Reserved.

#include "ViewModels/GxViewModel.h"

#include "Blueprint/UserWidget.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"

//-----------------------------------------------------------------------------------------
void UGxViewModel::Activate()
{
	if( ActiveCount == 0 )
	{
		BindModel();
	}

	ActiveCount ++;
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxViewModel::Deactivate()
{
	ActiveCount --;

	if( ActiveCount == 0 )
	{
		UnbindModel();
	}
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxViewModel::Rebind()
{
	if( ActiveCount > 0 )
	{
		UnbindModel();
		BindModel();
	}
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxViewModel::Shutdown()
{
	if( ActiveCount > 0 )
	{
		ActiveCount	=	0;
		UnbindModel();
	}
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
APlayerController* UGxViewModel::GetPlayerController() const
{
	const ULocalPlayer* Player	=	LocalPlayer.Get();
	
	if( Player != nullptr )
	{
		return Player->GetPlayerController( Player->GetWorld() );
	}

	return nullptr;
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
UActorComponent* UGxViewModel::FindPlayerComponent(TSubclassOf<UActorComponent> Class) const
{
	const APlayerController* PC		=	GetPlayerController();
	if( PC != nullptr )
	{
		return nullptr;
	}

	if( PC->PlayerState != nullptr )
	{
		if( UActorComponent* Found	=	PC->PlayerState->FindComponentByClass( Class ) )
		{
			return Found;
		}
	}

	if( PC->GetPawn() != nullptr )
	{
		return PC->GetPawn()->FindComponentByClass( Class );
	}

	return nullptr;
}
//-----------------------------------------------------------------------------------------
