// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TheGameInterface.h"
#include "PlayerCharacter.generated.h"


class UGameplayAbility;
class UGameplayEffect;
struct FInputActionValue;
class UDataTable;
struct FDialogueTableRow;
struct FTimerHandle;

UCLASS()
class THESWORDOFAUTUMN_API APlayerCharacter : public ACharacter, public ITheGameInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	class USpringArmComponent * SpringArm;
	UPROPERTY(EditAnywhere)
	class UCameraComponent * Camera;
	UPROPERTY(EditDefaultsOnly)
	class UAbilitySystemComponent* AbilitySystemComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Controls")
	class UInputMappingContext* InputMappingContext;
	UPROPERTY(EditDefaultsOnly, Category = "Controls")
	class UInputAction* MoveForwardOrBackwardAction;
	UPROPERTY(EditDefaultsOnly, Category = "Controls")
	class UInputAction* MoveRightOrLeftAction;
	UPROPERTY(EditDefaultsOnly, Category = "Controls")
	class UInputAction* TalkGoodAction;
	UPROPERTY(EditDefaultsOnly, Category = "Controls")
	class UInputAction* TalkBadAction;

	UPROPERTY(EditAnywhere, Category = "Dialogue")
	UDataTable* PositiveResponseDataTable;
	TArray<FDialogueTableRow*> PositiveResponses;
	UPROPERTY(EditAnywhere, Category = "Dialogue")
	UDataTable* NegativeResponseDataTable;
	TArray<FDialogueTableRow*> NegativeResponses;
	FString CurrentResponse;
	UPROPERTY(EditAnywhere, Category = "Dialogue")
	TSubclassOf<class UUserWidget> TheDialogueWidget;
	UUserWidget* DialogueWidget;
	FTimerHandle HideDialogueWidgetTimerHandle;
	//The NPC that the player is currently interacting with
	AActor* CurrentNPC;

	float PlayerMovingSpeed;

	const class UPlayerAttributeSet* AttributeSet;
	UPROPERTY(EditAnywhere, Category = "GAS")
	TSubclassOf<UGameplayAbility> TalkGoodAbility;
	UPROPERTY(EditAnywhere, Category = "GAS")
	TSubclassOf<UGameplayAbility> TalkBadAbility;
	UPROPERTY(EditAnywhere, Category = "GAS")
	TSubclassOf<UGameplayEffect> DecreaseHealthGameplayEffect;
	UPROPERTY(EditAnywhere, Category = "GAS")
	TSubclassOf<UGameplayEffect> IncreaseHungerGameplayEffect;
	UPROPERTY(EditAnywhere, Category = "GAS")
	TSubclassOf<UGameplayEffect> DecreaseHydrationGameplayEffect;
	UPROPERTY(EditAnywhere, Category = "GAS")
	TSubclassOf<UGameplayEffect> IncreasePlayerHonorGameplayEffect;
	UPROPERTY(EditAnywhere, Category = "GAS")
	TSubclassOf<UGameplayEffect> DecreasePlayerHonorGameplayEffect;
	UPROPERTY(EditAnywhere, Category = "GAS")
	float EffectHungerAndHydrationAndHealthTime = 2;

	float MaxHealth ;
	float CurrentHealth;
	UPROPERTY(EditAnywhere)
	float MaxHunger = 100.0f;
	float CurrentHunger;
	float MaxHydration;
	float CurrentHydration;
	float MaxHonor;
	float CurrentHonor;
	
	//This Increasing Hydration Rate changes depending on the weather
	float DecreaseHydrationRate;

	UPROPERTY(EditDefaultsOnly)
	bool bIsUsingRootMotion = false;
	bool bCanDecreasePlayerMovingSpeed;
	bool bPlayerCanTalk;
	FTimerHandle SetPlayerCanTalkTimerHandle;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Sets default values for this character's properties
	APlayerCharacter();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void NotifyControllerChanged() override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void MoveForwardOrBackward(const FInputActionValue& Value);
	void MoveRightOrLeft(const FInputActionValue& Value);
	
	void ActivateTalkGoodAbility();
	void ActivateTalkBadAbility();
	void ApplyDecreaseHealthGameplayEffect();
	void ApplyIncreaseHungerGameplayEffect();
	void ApplyDecreaseHydrationGameplayEffect();

	virtual void GetPositiveResponses() override;
	virtual void GetNegativeResponses() override;
	virtual void ShowDialogueWidget() override;
	virtual void HideDialogueWidget() override;
	virtual void TalkGood() override;
	virtual void TalkBad() override;
	UFUNCTION(BlueprintPure)
	virtual FString GetResponse() const override;

	void SetPlayerCanTalkToTrue();

	UFUNCTION(BlueprintPure)
	AActor* GetCurrentNPC() const;
	UFUNCTION(BlueprintPure)
	float GetHealthPercentage() const;
	UFUNCTION(BlueprintPure)
	float GetHungerPercentage() const;
	UFUNCTION(BlueprintPure)
	float GetHydrationPercentage() const;
	UFUNCTION(BlueprintPure)
	float GetHonorPercentage() const;
};
