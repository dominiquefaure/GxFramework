// Copyright Dominique Faure. All Rights Reserved.

#pragma once
#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Items/GxItemFragment.h"
#include "GxItemDefinition.generated.h"


/*
* Definition for an item.
*/
UCLASS( Blueprintable, BlueprintType, Abstract, Const )
class GXCORE_API UGxItemDefinition : public UObject
{
	GENERATED_BODY()

public:

#pragma region "Properties"

	UPROPERTY(VisibleAnywhere)
	FGuid ItemId;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag ItemType;

	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly, Instanced )
	TArray<TObjectPtr<UGxItemFragment>> Fragments;

	
#pragma endregion


public:
	UGxItemDefinition();


public:

	virtual void PostDuplicate(EDuplicateMode::Type DuplicateMode) override;


public:

	UFUNCTION(BlueprintCallable, CallInEditor)
	void RegenerateItemId();

public:

	UFUNCTION(BlueprintCallable)
	UGxItemFragment* GetFragmentByClass( TSubclassOf<UGxItemFragment> FragmentClass ) const;

//	UFUNCTION( BlueprintCallable )
//	static const UGxItemFragment* GetFragmentByClass( const TSubclassOf<UGxItemDefinition> ItemDefinition, const TSubclassOf<UGxItemFragment> FragmentClass );


};