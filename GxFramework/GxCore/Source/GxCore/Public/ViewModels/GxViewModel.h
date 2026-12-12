// Copyright Dominique Faure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/LocalPlayer.h"
#include "MVVMViewModelBase.h"
#include "GxViewModel.generated.h"

class APlayerController;

/** Base of every ViewModel that reads gameplay data. It only listens to the game while someone uses it. */
UCLASS(Abstract)
class GXCORE_API UGxViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	void Initialize(ULocalPlayer* InLocalPlayer) { LocalPlayer = InLocalPlayer; }

	/** Ref-counted: a menu and a HUD can share the same ViewModel. */
	void Activate();
	void Deactivate();

	/** The controller or pawn changed: drop the old model and bind the new one. */
	void Rebind();
	void Shutdown();

protected:
	/** Find the gameplay objects, subscribe to them, then push the current values. */
	virtual void BindModel() {}
	/** Unsubscribe. Must be safe if nothing was bound. */
	virtual void UnbindModel() {}

	APlayerController* GetPlayerController() const;

	/** Looks on the PlayerState first (survives respawn), then on the Pawn. */
	UActorComponent* FindPlayerComponent( TSubclassOf<UActorComponent> Class ) const;

	template <class T>
	T* FindPlayerComponent() const
	{
		return Cast<T>( FindPlayerComponent(T::StaticClass()) );
	}

private:
	TWeakObjectPtr<ULocalPlayer> LocalPlayer;
	int32 ActiveCount = 0;
};
