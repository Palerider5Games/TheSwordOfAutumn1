// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_TalkGood.generated.h"

/**
 * 
 */
UCLASS()
class THESWORDOFAUTUMN_API UBTTask_TalkGood : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	
public:
	class ANPC* NPCActor;
	class ANPCController* NPCController;

	UBTTask_TalkGood();
	
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
