// Copyright Dominique Faure. All Rights Reserved.

#pragma once
#include "CoreMinimal.h"
#include "GxItemFragment.generated.h"

class UGxItemInstance;

/*
* Base Struct for all items Fragments
*/
UCLASS( Blueprintable, BlueprintType, Abstract, DefaultToInstanced, EditInlineNew )
class GXCORE_API UGxItemFragment : public UObject
{
	GENERATED_BODY()


public:

	UFUNCTION( BlueprintNativeEvent )
	void OnInstanceCreated( UGxItemInstance* ItemInstance );

};