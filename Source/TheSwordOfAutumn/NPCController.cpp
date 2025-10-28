// Fill out your copyright notice in the Description page of Project Settings.


#include "NPCController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NPC.h"



void ANPCController::BeginPlay()
{
    Super::BeginPlay();

    if (NPCBehaviorTree)
    {
        RunBehaviorTree(NPCBehaviorTree);
    }

    OwnedNPC = Cast<ANPC>(GetPawn());
}

void ANPCController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    GetBlackboardComponent()->SetValueAsBool(TEXT("IsBeingTalkedToInAGoodWay"), OwnedNPC->bIsBeingTalkedToInAGoodWay);
    GetBlackboardComponent()->SetValueAsBool(TEXT("IsBeingTalkedToInABadWay"), OwnedNPC->bIsBeingTalkedToInABadWay);
}
