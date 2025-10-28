// Fill out your copyright notice in the Description page of Project Settings.


#include "NPC.h"
#include "Components/WidgetComponent.h"
#include "Components/SphereComponent.h"
#include "DialogueTable.h"
#include "TimerManager.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
ANPC::ANPC()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	InteractionWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("Interaction Widget"));
	InteractionWidget->SetupAttachment(RootComponent);
	InteractionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("Interaction Sphere"));
	InteractionSphere->SetupAttachment(RootComponent);

	Tags.Add(TEXT("NPC"));
	
	bIsBeingTalkedToInAGoodWay = bIsBeingTalkedToInABadWay = bHasTalkedToThePlayer = bInteractionWidgetVisible = false;
}

// Called when the game starts or when spawned
void ANPC::BeginPlay()
{
	Super::BeginPlay();
	
	InteractionWidget->SetVisibility(false);

	GetPositiveResponses();
	GetNegativeResponses();
}

// Called every frame
void ANPC::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ShowOrHideInteractionWidget();
}

// Called to bind functionality to input
void ANPC::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ANPC::ShowOrHideInteractionWidget()
{
	if(InteractionSphere->IsOverlappingActor(GetWorld()->GetFirstPlayerController()->GetPawn()) && !bInteractionWidgetVisible)
	{
		InteractionWidget->SetVisibility(true);
		bInteractionWidgetVisible = true;
	}
	else if(!InteractionSphere->IsOverlappingActor(GetWorld()->GetFirstPlayerController()->GetPawn()) && bInteractionWidgetVisible)
	{
		InteractionWidget->SetVisibility(false);
		bInteractionWidgetVisible = false;
	}
}

void ANPC::GetPositiveResponses()
{
	if(PositiveResponseDataTable)
	{
		PositiveResponseDataTable->GetAllRows(TEXT("Positive Responses"), PositiveResponses);
	}
}

void ANPC::GetNegativeResponses()
{
	if(NegativeResponseDataTable)
	{
		NegativeResponseDataTable->GetAllRows(TEXT("Negative Responses"), NegativeResponses);
	}
}

void ANPC::ShowDialogueWidget()
{
	if(TheDialogueWidget)
	{
		DialogueWidget = CreateWidget<UUserWidget>(GetWorld(), TheDialogueWidget);

		if(DialogueWidget)
		{
			DialogueWidget->AddToViewport();
		}
	}
}

void ANPC::HideDialogueWidget()
{
	if(DialogueWidget)
	{
		DialogueWidget->RemoveFromParent();
	}
}

void ANPC::TalkGood()
{
	if(PositiveResponses.Num() != 0)
	{
		int RandomResponseIndex = UKismetMathLibrary::RandomIntegerInRange(0, PositiveResponses.Num() - 1);
		CurrentResponse =  PositiveResponses[RandomResponseIndex]->CharacterName + PositiveResponses[RandomResponseIndex]->DialogueText;
		ShowDialogueWidget();
		GetWorldTimerManager().SetTimer(HideDialogueWidgetTimerHandle, this, &ANPC::HideDialogueWidget, 3.0f, false);
	}
}

void ANPC::TalkBad()
{
	if(NegativeResponses.Num() != 0)
	{
		int RandomResponseIndex = UKismetMathLibrary::RandomIntegerInRange(0, NegativeResponses.Num() - 1);
		CurrentResponse =  NegativeResponses[RandomResponseIndex]->CharacterName + NegativeResponses[RandomResponseIndex]->DialogueText;
		ShowDialogueWidget();
		GetWorldTimerManager().SetTimer(HideDialogueWidgetTimerHandle, this, &ANPC::HideDialogueWidget, 3.0f, false);
	}
}

FString ANPC::GetResponse() const
{
	return CurrentResponse;
}
