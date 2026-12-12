// Copyright Dominique Faure. All Rights Reserved.

#include "ViewModels/GxViewModelResolver.h"
#include "ViewModels/GxViewModelSubsystem.h"

//-----------------------------------------------------------------------------------------
UObject* UGxViewModelResolver::CreateInstance( const UClass* ExpectedType, const UUserWidget* UserWidget, const UMVVMView* View ) const
{
	if( UserWidget == nullptr )
	{
		return nullptr;
	}

	if( ExpectedType == nullptr )
	{
		return nullptr;
	}

	if( !ExpectedType->IsChildOf(UMVVMViewModelBase::StaticClass()) )
	{
		return nullptr;
	}

	const ULocalPlayer* Player = UserWidget->GetOwningLocalPlayer();
	if( Player == nullptr )
	{
		return nullptr;
	}

	UGxViewModelSubsystem* Subsystem	= Player->GetSubsystem<UGxViewModelSubsystem>();
	if( Subsystem == nullptr )
	{
		return nullptr;
	}

	return Subsystem->GetOrCreate(const_cast<UClass*>(ExpectedType));
}
//-----------------------------------------------------------------------------------------
