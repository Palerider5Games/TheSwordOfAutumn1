// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "DialogueTable.generated.h"

/**
 * 
 */
UCLASS()
class THESWORDOFAUTUMN_API UDialogueTable : public UDataTable
{
	GENERATED_BODY()
	
};

USTRUCT(BlueprintType)
struct FDialogueTableRow : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString CharacterName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString DialogueText;
};
