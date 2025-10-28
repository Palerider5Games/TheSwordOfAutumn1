// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_TalkBad.h"
#include "NPC.h"
#include "NPCController.h"
#include "BehaviorTree/BlackboardComponent.h"


UBTTask_TalkBad::UBTTask_TalkBad()
{
    NodeName = TEXT("Talk Bad");
}

EBTNodeResult::Type UBTTask_TalkBad::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    NPCController = Cast<ANPCController>(OwnerComp.GetAIOwner());
    NPCActor = Cast<ANPC>(NPCController->GetPawn());
    
    if(!NPCActor->bHasTalkedToThePlayer)
    {
        NPCActor->TalkBad();
        NPCActor->bHasTalkedToThePlayer = true;
        NPCActor->bIsBeingTalkedToInABadWay = false;
        return EBTNodeResult::Succeeded;
    }

    return EBTNodeResult::Failed;
}

