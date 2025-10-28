// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_TalkBad.generated.h"

/**
 * 
 */
UCLASS()
class THESWORDOFAUTUMN_API UBTTask_TalkBad : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	
public:
	class ANPC* NPCActor;
	class ANPCController* NPCController;

	UBTTask_TalkBad();
	
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
