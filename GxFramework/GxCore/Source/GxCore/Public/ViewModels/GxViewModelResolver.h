// Copyright Dominique Faure. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "View/MVVMViewModelContextResolver.h"
#include "GxViewModelResolver.generated.h"


UCLASS()
class GXCORE_API UGxViewModelResolver : public UMVVMViewModelContextResolver
{
	GENERATED_BODY()

public:
	virtual UObject* CreateInstance( const UClass* ExpectedType, const UUserWidget* UserWidget, const UMVVMView* View ) const override;
};
