// Copyright Dominique Faure. All Rights Reserved.

#pragma once
#include "CoreMinimal.h"
#include "GxInputConfig.h"
#include "GxInputComponent.generated.h"

class UGxInputProcessor;

USTRUCT( BlueprintType )
struct FGxInputConfigHandle
{
	GENERATED_BODY()

	TObjectPtr<UGxInputConfig> InputConfig;

	//Instanced processors
	UPROPERTY(Transient)
	TArray<TObjectPtr<UGxInputProcessor>> InstancedInputProcessors;

};


UCLASS(ClassGroup = (Gx), meta = (BlueprintSpawnableComponent))
class GXINPUT_API UGxInputComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UGxInputComponent();

// Properties
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<class UGxInputConfig> DefaultInputConfig;

	/**
	 * Get the current active input configuration
	 */
	UFUNCTION(BlueprintCallable, Category = "Input")
	UGxInputConfig* GetInputConfig() const { return ActiveInputConfig; }

// Methods
public:

	UFUNCTION( BlueprintCallable , Category = "Input" )
	void AddInputConfig( UGxInputConfig* InputConfig );

	UFUNCTION( BlueprintCallable , Category = "Input" )
	void RemoveInputConfig( UGxInputConfig* InputConfig );



protected:

	virtual void BeginPlay() override;


	int GetInputConfigHandleIndex( UGxInputConfig* InputConfig );

	FGxInputConfigHandle* GetInputConfigHandle( UGxInputConfig* InputConfig );


private:

	// The different input configs registered.
	UPROPERTY(Transient)
	TArray<FGxInputConfigHandle> InputConfigHandles;

	/** The active input configuration (not directly editable at runtime) */
	UPROPERTY(Transient)
	TObjectPtr<UGxInputConfig> ActiveInputConfig;

	/** Instanced processors for runtime logic */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UGxInputProcessor>> InstancedInputProcessors;
};