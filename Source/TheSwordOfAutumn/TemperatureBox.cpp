// Fill out your copyright notice in the Description page of Project Settings.


#include "TemperatureBox.h"
#include "PlayerCharacter.h"



UTemperatureBox::UTemperatureBox()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UTemperatureBox::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    TArray<AActor*> OverlappingActors;
    GetOverlappingActors(OverlappingActors, APlayerCharacter::StaticClass());

    if(OverlappingActors.Num() == 0)
    {
        return;
    }

    for (AActor* Actor : OverlappingActors)
    {
        APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(Actor);
        if (PlayerCharacter -> ActorHasTag(TEXT("Player")))
        {   
            float HydrationRate = FMath::Max(0.2, (Temperature - 15.0f) / 15.0f);
            PlayerCharacter->DecreaseHydrationRate = HydrationRate;
        }
    }
}