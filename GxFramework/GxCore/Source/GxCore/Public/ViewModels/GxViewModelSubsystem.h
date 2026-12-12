// Copyright Dominique Faure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/LocalPlayer.h"
#include "MVVMViewModelBase.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "GxViewModelSubsystem.generated.h"

class APawn;
class APlayerController;
class UGxViewModel;

UCLASS()
class GXCORE_API UGxViewModelSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:
	UGxViewModel* GetOrCreate(TSubclassOf<UGxViewModel> Class);

// overrides
public:
	virtual void PlayerControllerChanged(APlayerController* NewPlayerController) override;
	virtual void Deinitialize() override;

private:
	void SetController(APlayerController* Controller);
	void RebindAll();

	UFUNCTION()
	void HandlePawnChanged(APawn* OldPawn, APawn* NewPawn);

// properties
private:
	UPROPERTY(Transient)
	TMap<TObjectPtr<UClass>, TObjectPtr<UGxViewModel>> ViewModels;

	TWeakObjectPtr<APlayerController> PlayerController;
};
