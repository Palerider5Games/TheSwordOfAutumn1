// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "TheGameInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UTheGameInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class THESWORDOFAUTUMN_API ITheGameInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void GetPositiveResponses() = 0;
	virtual void GetNegativeResponses() = 0;
	virtual void ShowDialogueWidget() = 0;
	virtual void HideDialogueWidget() = 0;
	virtual void TalkGood() = 0;
	virtual void TalkBad() = 0;
	virtual FString GetResponse() const = 0;
};
