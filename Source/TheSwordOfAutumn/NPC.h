// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TheGameInterface.h"
#include "NPC.generated.h"

class UDataTable;
struct FDialogueTableRow;
struct FTimerHandle;

UCLASS()
class THESWORDOFAUTUMN_API ANPC : public ACharacter, public ITheGameInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	class UWidgetComponent* InteractionWidget;
	UPROPERTY(EditAnywhere)
	class USphereComponent* InteractionSphere;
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

	bool bInteractionWidgetVisible;
	bool bIsBeingTalkedToInAGoodWay;
	bool bIsBeingTalkedToInABadWay;
	bool bHasTalkedToThePlayer;
	// Sets default values for this character's properties
	ANPC();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void ShowOrHideInteractionWidget();

	virtual void GetPositiveResponses() override;
	virtual void GetNegativeResponses() override;
	virtual void ShowDialogueWidget() override;
	virtual void HideDialogueWidget() override;
	virtual void TalkGood() override;
	virtual void TalkBad() override;
	UFUNCTION(BlueprintPure)
	virtual FString GetResponse() const override;

};
