// Fill out your copyright notice in the Description page of Project Settings.


#include "TalkBadGameplayAbility.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "PlayerCharacter.h"
#include "NPC.h"


void UTalkBadGameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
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
            if(NPC && !NPC->bIsBeingTalkedToInABadWay && PlayerCharacter->bPlayerCanTalk)
            {
                PlayerCharacter->CurrentNPC = NPC;
                PlayerCharacter->TalkBad();

                if(PlayerCharacter->CurrentHonor > 0)
                {
                    // Apply Decrease Player Honor gameplay effect to the player
                    FGameplayEffectContextHandle EffectContext = PlayerCharacter->AbilitySystemComponent->MakeEffectContext();
                    EffectContext.AddSourceObject(this);
                    FGameplayEffectSpecHandle SpecHandle = PlayerCharacter->AbilitySystemComponent->MakeOutgoingSpec(PlayerCharacter->DecreasePlayerHonorGameplayEffect, 1, EffectContext);
                    PlayerCharacter->AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
                }

                NPC->bIsBeingTalkedToInABadWay = true;
                NPC->bHasTalkedToThePlayer = false;
                break;
            }
        }
    }

    EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}