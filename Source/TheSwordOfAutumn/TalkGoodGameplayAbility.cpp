// Fill out your copyright notice in the Description page of Project Settings.


#include "TalkGoodGameplayAbility.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "PlayerCharacter.h"
#include "NPC.h"


void UTalkGoodGameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(ActorInfo->OwnerActor);

    TArray<AActor*> OverlappingActors;
    PlayerCharacter->GetOverlappingActors(OverlappingActors);
    
    for(AActor* OverlappingActor : OverlappingActors)
    {
        if(OverlappingActor->ActorHasTag("NPC"))
        {
            ANPC* NPC = Cast<ANPC>(OverlappingActor);
            if(NPC && !NPC->bIsBeingTalkedToInAGoodWay && PlayerCharacter->bPlayerCanTalk)
            {   
                PlayerCharacter->CurrentNPC = NPC;
                PlayerCharacter->TalkGood();

                if(PlayerCharacter->CurrentHonor < PlayerCharacter->MaxHonor)
                {
                    // Apply Increase Player Honor gameplay effect to the player
                    FGameplayEffectContextHandle EffectContext = PlayerCharacter->AbilitySystemComponent->MakeEffectContext();
                    EffectContext.AddSourceObject(this);
                    FGameplayEffectSpecHandle SpecHandle = PlayerCharacter->AbilitySystemComponent->MakeOutgoingSpec(PlayerCharacter->IncreasePlayerHonorGameplayEffect, 1, EffectContext);
                    PlayerCharacter->AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
                }

                NPC->bIsBeingTalkedToInAGoodWay = true;
                NPC->bHasTalkedToThePlayer = false;
                break;
            }
        }
    }

    EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}