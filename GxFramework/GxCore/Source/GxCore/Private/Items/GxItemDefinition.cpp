// Copyright Dominique Faure. All Rights Reserved.

#include "Items/GxItemDefinition.h"

//-----------------------------------------------------------------------------------------
UGxItemDefinition::UGxItemDefinition()
{
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxItemDefinition::RegenerateItemId()
{
	ItemId = FGuid::NewGuid();
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxItemDefinition::PostDuplicate(EDuplicateMode::Type DuplicateMode)
{
	if (DuplicateMode == EDuplicateMode::Normal)
	{
		ItemId = FGuid::NewGuid();
	}
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
UGxItemFragment* UGxItemDefinition::GetFragmentByClass( TSubclassOf<UGxItemFragment> FragmentClass ) const
{
	for( const TObjectPtr<UGxItemFragment>& Fragment : Fragments )
	{
		if( ( Fragment != nullptr ) && ( Fragment->IsA( FragmentClass ) ) )
		{
			return Fragment;
		}
	}
	return nullptr;
}
//-----------------------------------------------------------------------------------------
