// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GameplayTagContainer.h"
#include "GxItemInstance.generated.h"

USTRUCT( BlueprintType )
struct FGxItemInstanceDatas
{
	GENERATED_BODY()

// Properties
	UPROPERTY( EditAnywhere, BlueprintReadOnly )
	TSoftClassPtr<UGxItemDefinition> ItemDefinition;

	UPROPERTY( EditAnywhere, BlueprintReadOnly )
	TMap<FGameplayTag, float > ItemStats;

// Methods
	bool ContainsStat( FGameplayTag StatTag ) const;
	float GetStatValue( FGameplayTag StatTag ) const;
	void SetStatValue( FGameplayTag StatTag, float Value );

};

/**
 * 
 */
UCLASS(BlueprintType)
class GXCORE_API UGxItemInstance : public UObject
{
	GENERATED_BODY()
	
public:


	UPROPERTY( BlueprintReadOnly )
	FGxItemInstanceDatas Datas;

	UPROPERTY( Transient )
	TWeakObjectPtr<UGxItemDefinition> DefinitionCDO;

	UFUNCTION( BlueprintCallable, Category = "Item Instance", meta=(AutoCreateRefTerm = "InItemStats") )
	void Initialize( TSoftClassPtr<UGxItemDefinition> InItemDefinition , const TMap<FGameplayTag,float>& InItemStats );

	UFUNCTION( BlueprintCallable, BlueprintPure, Category = "Item Instance" )
	UGxItemDefinition* GetDefinitionCDO() const;

	UFUNCTION( BlueprintCallable, BlueprintPure, Category = "Item Stats", meta = (Categories = "Item.Stat") )
	float GetStatValue( FGameplayTag StatTag ) const;

	UFUNCTION( BlueprintCallable, Category = "Item Stats", meta = (Categories = "Item.Stat") )
	void SetStatValue( FGameplayTag StatTag, float Value );

private: 
	UClass* LoadDefinitionClass( TSoftClassPtr<UGxItemDefinition> DefinitionClass );

};
