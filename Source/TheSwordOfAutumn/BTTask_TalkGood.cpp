// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_TalkGood.h"
#include "NPC.h"
#include "NPCController.h"
#include "BehaviorTree/BlackboardComponent.h"


UBTTask_TalkGood::UBTTask_TalkGood()
{
    NodeName = TEXT("Talk Good");
}

EBTNodeResult::Type UBTTask_TalkGood::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    NPCController = Cast<ANPCController>(OwnerComp.GetAIOwner());
    NPCActor = Cast<ANPC>(NPCController->GetPawn());
    
    if(!NPCActor->bHasTalkedToThePlayer)
    {
        NPCActor->TalkGood();
        NPCActor->bHasTalkedToThePlayer = true;
        NPCActor->bIsBeingTalkedToInAGoodWay = false;
        return EBTNodeResult::Succeeded;
    }

    return EBTNodeResult::Failed;
}

