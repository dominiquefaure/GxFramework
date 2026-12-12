// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/GxItemInstance.h"

//-----------------------------------------------------------------------------------------
bool FGxItemInstanceDatas::ContainsStat( FGameplayTag StatTag ) const
{
	return ItemStats.Contains( StatTag );
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
float FGxItemInstanceDatas::GetStatValue( FGameplayTag StatTag ) const
{
	return ItemStats.FindRef( StatTag );
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void FGxItemInstanceDatas::SetStatValue( FGameplayTag StatTag, float Value )
{
	ItemStats.Add( StatTag, Value );
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxItemInstance::Initialize( TSoftClassPtr<UGxItemDefinition> InItemDefinition , const TMap<FGameplayTag, float>& InItemStats )
{

	UClass* DefinitionClass = LoadDefinitionClass( InItemDefinition );

	if( DefinitionClass == nullptr )
	{
		UE_LOG( LogTemp , Error , TEXT("UGxItemInstance::Initialize - FAil to initialize the Class") );
		return;
	}

	// save ref to the CDO of the Definition.
	DefinitionCDO	=	Cast<UGxItemDefinition>( DefinitionClass->GetDefaultObject() );

	// Save the Instance Data to the dedicated Struct
	Datas.ItemDefinition = InItemDefinition;
	if( !InItemStats.IsEmpty() )
	{
		Datas.ItemStats = InItemStats;
	}

	for( UGxItemFragment* Fragment : DefinitionCDO->Fragments )
	{
		Fragment->OnInstanceCreated( this );
	}

}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
UClass* UGxItemInstance::LoadDefinitionClass( TSoftClassPtr<UGxItemDefinition> DefinitionClass )
{
	if( DefinitionClass.IsNull() )
	{
		return nullptr;
	}

	return DefinitionClass.LoadSynchronous();
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
UGxItemDefinition* UGxItemInstance::GetDefinitionCDO() const
{
	return DefinitionCDO.Get();
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
float UGxItemInstance::GetStatValue( FGameplayTag StatTag ) const
{
	return Datas.GetStatValue( StatTag );
}
//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
void UGxItemInstance::SetStatValue( FGameplayTag StatTag, float Value )
{
	Datas.SetStatValue( StatTag, Value );
}
//-----------------------------------------------------------------------------------------
