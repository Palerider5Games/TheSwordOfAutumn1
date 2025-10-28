// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "NPCController.generated.h"

/**
 * 
 */
UCLASS()
class THESWORDOFAUTUMN_API ANPCController : public AAIController
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	class UBehaviorTree* NPCBehaviorTree;

	class ANPC* OwnedNPC;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
};
