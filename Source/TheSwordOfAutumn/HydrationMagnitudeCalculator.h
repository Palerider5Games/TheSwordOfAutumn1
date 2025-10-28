// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "HydrationMagnitudeCalculator.generated.h"

/**
 * 
 */
UCLASS()
class THESWORDOFAUTUMN_API UHydrationMagnitudeCalculator : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
	
public:
	FGameplayEffectAttributeCaptureDefinition HydrationAttributeDef;

	UHydrationMagnitudeCalculator();

	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

};
