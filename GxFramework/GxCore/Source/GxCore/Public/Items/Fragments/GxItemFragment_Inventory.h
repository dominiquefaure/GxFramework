// Copyright Dominique Faure. All Rights Reserved.

#pragma once
#include "CoreMinimal.h"
#include "Items/GxItemFragment.h"
#include "GxItemFragment_Inventory.generated.h"

/*
* Base Struct for all items Fragments
*/
UCLASS()
class GXCORE_API UGxItemFragment_Inventory : public UGxItemFragment
{
	GENERATED_BODY()

public:

	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly )
	FText ItemName;

	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly )
	FText ItemDescription;

	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly )
	TObjectPtr<UTexture2D> ItemIcon;

	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly )
	FGameplayTagContainer ItemType;

	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly )
	bool CanBeStacked = false;

	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "CanBeStacked" ) )
	int MaxStackCount = 1;
};