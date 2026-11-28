// Copyright Dominique Faure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GxAbilitySystemComponent.generated.h"

class UGxAbilitySet; 
struct FGxAbilitySetHandle;

/**
 * 
 */
UCLASS( ClassGroup=( Gx ) , meta=( BlueprintSpawnableComponent ) )
class GXCORE_API UGxAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	

// Properties

public:
	// Set of Properties granted by default. those abilities cannot be removed.
	UPROPERTY( EditDefaultsOnly , BlueprintReadOnly , Category = "Abilities" )
	TArray<TObjectPtr<UGxAbilitySet>> DefaultAbilitySets;

private:
	UPROPERTY()
	TArray<FGxAbilitySetHandle> RegisteredAbilitySets;


// Methods
public:

	// Overrides
public:
	virtual void BeginPlay() override;


	UFUNCTION(BlueprintCallable)
	void RegisterAbilitySet( UGxAbilitySet* AbilitySet , FGxAbilitySetHandle& OutHandle );

	UFUNCTION(BlueprintCallable)
	void UnRegisterAbilitySet( UGxAbilitySet* AbilitySet );

	UFUNCTION(BlueprintCallable)
	void UnRegisterAbilitySetFromHandle( FGxAbilitySetHandle& Handle );

private:

	// Get the handle for a registered ability set
	FGxAbilitySetHandle* GetAbilitySetHandle( UGxAbilitySet* AbilitySet );

};
