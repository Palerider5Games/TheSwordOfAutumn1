// Fill out your copyright notice in the Description page of Project Settings.


#include "HydrationMagnitudeCalculator.h"
#include "PlayerAttributeSet.h"
#include "PlayerCharacter.h"


UHydrationMagnitudeCalculator::UHydrationMagnitudeCalculator()
{
    HydrationAttributeDef = FGameplayEffectAttributeCaptureDefinition(UPlayerAttributeSet::GetHydrationAttribute(),
    EGameplayEffectAttributeCaptureSource::Source, false);

    RelevantAttributesToCapture.Add(HydrationAttributeDef);
}

float UHydrationMagnitudeCalculator::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
    float Hydration = 0.f;
    
    const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
    const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

    FAggregatorEvaluateParameters EvaluationParameters;
    EvaluationParameters.SourceTags = SourceTags;
    EvaluationParameters.TargetTags = TargetTags;

    GetCapturedAttributeMagnitude(HydrationAttributeDef, Spec, EvaluationParameters, Hydration);

    AActor* PlayerActor = Spec.GetContext().GetOriginalInstigator();
    APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(PlayerActor);

    UE_LOG(LogTemp, Warning, TEXT("Effect"));

    return (PlayerCharacter->DecreaseHydrationRate * -1.0);

}
