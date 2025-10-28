// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "PlayerAttributeSet.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DialogueTable.h"
#include "TimerManager.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
APlayerCharacter::APlayerCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm -> SetupAttachment(RootComponent);
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera -> SetupAttachment(SpringArm);

	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));

	Tags.Add(TEXT("Player"));

	//Most of this values are just temporary placeholders, they will be set in the BeginPlay function
	MaxHealth = CurrentHealth = CurrentHunger = MaxHydration = CurrentHydration = MaxHonor = CurrentHonor = PlayerMovingSpeed = 1.0f;
	DecreaseHydrationRate = 0.2;

	bCanDecreasePlayerMovingSpeed = bPlayerCanTalk = true;
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	AttributeSet = AbilitySystemComponent->GetSet<UPlayerAttributeSet>();
	AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(TalkGoodAbility, 1, 0, this));
	AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(TalkBadAbility, 1, 0, this));

	if(AttributeSet)
	{
		MaxHealth = AbilitySystemComponent->GetNumericAttribute(AttributeSet->GetHealthAttribute());
		CurrentHealth = MaxHealth;

		CurrentHunger = AbilitySystemComponent->GetNumericAttribute(AttributeSet->GetHungerAttribute());

		MaxHydration = AbilitySystemComponent->GetNumericAttribute(AttributeSet->GetHydrationAttribute());
		CurrentHydration = MaxHydration;

		//The player starts with half of the maximum honor
		CurrentHonor = AbilitySystemComponent->GetNumericAttribute(AttributeSet->GetHonorAttribute());
		MaxHonor = CurrentHonor * 2;
	}

	FTimerHandle IncreaseHungerTimerHandle;
	FTimerHandle DecreaseHydrationTimerHandle;
	FTimerHandle DecreaseHealthTimerHandle;

	GetWorldTimerManager().SetTimer(IncreaseHungerTimerHandle, this, &APlayerCharacter::ApplyIncreaseHungerGameplayEffect, EffectHungerAndHydrationAndHealthTime, true);
	GetWorldTimerManager().SetTimer(DecreaseHydrationTimerHandle, this, &APlayerCharacter::ApplyDecreaseHydrationGameplayEffect, EffectHungerAndHydrationAndHealthTime, true);
	GetWorldTimerManager().SetTimer(DecreaseHealthTimerHandle, this, &APlayerCharacter::ApplyDecreaseHealthGameplayEffect, EffectHungerAndHydrationAndHealthTime, true);

	GetPositiveResponses();
	GetNegativeResponses();
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CurrentHealth = AbilitySystemComponent->GetNumericAttribute(AttributeSet->GetHealthAttribute());
	CurrentHunger = AbilitySystemComponent->GetNumericAttribute(AttributeSet->GetHungerAttribute());
	CurrentHydration = AbilitySystemComponent->GetNumericAttribute(AttributeSet->GetHydrationAttribute());
	CurrentHonor = AbilitySystemComponent->GetNumericAttribute(AttributeSet->GetHonorAttribute());

	if((CurrentHydration <= MaxHydration * 0.2) && bCanDecreasePlayerMovingSpeed)
	{
		PlayerMovingSpeed = 0.3f;
		bCanDecreasePlayerMovingSpeed = false;
	}
	else if((CurrentHydration > MaxHydration * 0.2) && (!bCanDecreasePlayerMovingSpeed))
	{
		PlayerMovingSpeed = 1.0f;
		bCanDecreasePlayerMovingSpeed = true;
	}
}

void APlayerCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
	
		if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(PlayerController->GetLocalPlayer()))
		{
			
			if (InputMappingContext)
			{
				UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("RotatePlayer"), this, &APlayerCharacter::AddControllerYawInput);

	if(UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if(MoveForwardOrBackwardAction)
		{
			EnhancedInputComponent->BindAction(MoveForwardOrBackwardAction, ETriggerEvent::Triggered, this, &APlayerCharacter::MoveForwardOrBackward);
		}

		if(MoveRightOrLeftAction)
		{
			EnhancedInputComponent->BindAction(MoveRightOrLeftAction, ETriggerEvent::Triggered, this, &APlayerCharacter::MoveRightOrLeft);
		}

		if(TalkGoodAction)
		{
			EnhancedInputComponent->BindAction(TalkGoodAction, ETriggerEvent::Triggered, this, &APlayerCharacter::ActivateTalkGoodAbility);
		}

		if(TalkBadAction)
		{
			EnhancedInputComponent->BindAction(TalkBadAction, ETriggerEvent::Triggered, this, &APlayerCharacter::ActivateTalkBadAbility);
		}
	}
}

void APlayerCharacter::MoveForwardOrBackward(const FInputActionValue& Value)
{
	AddMovementInput(GetActorForwardVector() * Value.Get<float>() * PlayerMovingSpeed);

	// If we are using root motion, we don't need to update the rotation manually
	if(!bIsUsingRootMotion)
	{
		FVector PlayerVelocityVector = GetMovementComponent()->Velocity;

		//I have subtracted 90 degrees on the yaw axis because in the Blueprint-the skeletal mesh rotation is -90 on the yaw axis
		FRotator MeshRotation = FMath::RInterpTo(GetMesh()->GetComponentRotation(), FRotator(0, PlayerVelocityVector.Rotation().Yaw - 90, 0),
		GetWorld()->GetDeltaSeconds(), 10.0f);
		
		GetMesh()->SetWorldRotation(MeshRotation);
	}
}

void APlayerCharacter::MoveRightOrLeft(const FInputActionValue& Value)
{
	AddMovementInput(GetActorRightVector() * Value.Get<float>() * PlayerMovingSpeed);

	// If we are using root motion, we don't need to update the rotation manually
	if(!bIsUsingRootMotion)
	{
		FVector PlayerVelocityVector = GetMovementComponent()->Velocity;

		//I have subtracted 90 degrees on the yaw axis because in the Blueprint-the skeletal mesh rotation is -90 on the yaw axis
		FRotator MeshRotation = FMath::RInterpTo(GetMesh()->GetComponentRotation(), FRotator(0, PlayerVelocityVector.Rotation().Yaw - 90, 0),
		GetWorld()->GetDeltaSeconds(), 10.0f);

		GetMesh()->SetWorldRotation(MeshRotation);
	}
}

void APlayerCharacter::ActivateTalkGoodAbility()
{
	if(TalkGoodAbility)
	{
		AbilitySystemComponent->TryActivateAbilityByClass(TalkGoodAbility);
	}
}

void APlayerCharacter::ActivateTalkBadAbility()
{
	if(TalkBadAbility)
	{
		AbilitySystemComponent->TryActivateAbilityByClass(TalkBadAbility);
	}
}

void APlayerCharacter::ApplyDecreaseHealthGameplayEffect()
{
	if(DecreaseHealthGameplayEffect && CurrentHealth > 0.0f && (CurrentHunger >= MaxHunger || CurrentHydration <= 0))
	{
		FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
		EffectContext.AddSourceObject(this);
		FGameplayEffectSpecHandle EffectSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(DecreaseHealthGameplayEffect, 1.0f, EffectContext);

		if(EffectSpecHandle.IsValid())
		{
			AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
		}
	}
}

void APlayerCharacter::ApplyIncreaseHungerGameplayEffect()
{
	if(IncreaseHungerGameplayEffect && CurrentHunger < MaxHunger)
	{
		FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
		EffectContext.AddSourceObject(this);
		FGameplayEffectSpecHandle EffectSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(IncreaseHungerGameplayEffect, 1.0f, EffectContext);

		if(EffectSpecHandle.IsValid())
		{
			AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
		}
	}
}

void APlayerCharacter::ApplyDecreaseHydrationGameplayEffect()
{
	if(DecreaseHydrationGameplayEffect && CurrentHydration > 0)
	{
		FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
		EffectContext.AddSourceObject(this);
		FGameplayEffectSpecHandle EffectSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(DecreaseHydrationGameplayEffect, 1.0f, EffectContext);

		if(EffectSpecHandle.IsValid())
		{
			AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
		}
	}
}

void APlayerCharacter::GetPositiveResponses()
{
	if(PositiveResponseDataTable)
	{
		PositiveResponseDataTable->GetAllRows(TEXT("Positive Responses"), PositiveResponses);
	}
}

void APlayerCharacter::GetNegativeResponses()
{
	if(NegativeResponseDataTable)
	{
		NegativeResponseDataTable->GetAllRows(TEXT("Negative Responses"), NegativeResponses);
	}
}

void APlayerCharacter::ShowDialogueWidget()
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

void APlayerCharacter::HideDialogueWidget()
{
	if(DialogueWidget)
	{
		DialogueWidget->RemoveFromParent();
	}
}

void APlayerCharacter::TalkGood()
{
	if(PositiveResponses.Num() != 0)
	{
		int RandomResponseIndex = UKismetMathLibrary::RandomIntegerInRange(0, PositiveResponses.Num() - 1);
		CurrentResponse =  PositiveResponses[RandomResponseIndex]->CharacterName + PositiveResponses[RandomResponseIndex]->DialogueText;
		ShowDialogueWidget();
		GetWorldTimerManager().SetTimer(HideDialogueWidgetTimerHandle, this, &APlayerCharacter::HideDialogueWidget, 3.0f, false);

		bPlayerCanTalk = false;
		GetWorldTimerManager().SetTimer(SetPlayerCanTalkTimerHandle, this, &APlayerCharacter::SetPlayerCanTalkToTrue, 3.0f, false);
	}
}

void APlayerCharacter::TalkBad()
{
	if(NegativeResponses.Num() != 0)
	{
		int RandomResponseIndex = UKismetMathLibrary::RandomIntegerInRange(0, NegativeResponses.Num() - 1);
		CurrentResponse =  NegativeResponses[RandomResponseIndex]->CharacterName + NegativeResponses[RandomResponseIndex]->DialogueText;
		ShowDialogueWidget();
		GetWorldTimerManager().SetTimer(HideDialogueWidgetTimerHandle, this, &APlayerCharacter::HideDialogueWidget, 3.0f, false);

		bPlayerCanTalk = false;
		GetWorldTimerManager().SetTimer(SetPlayerCanTalkTimerHandle, this, &APlayerCharacter::SetPlayerCanTalkToTrue, 3.0f, false);	
	}
}

FString APlayerCharacter::GetResponse() const
{
	return CurrentResponse;
}

void APlayerCharacter::SetPlayerCanTalkToTrue()
{
	bPlayerCanTalk = true;
}

AActor* APlayerCharacter::GetCurrentNPC() const
{
	return CurrentNPC;
}

float APlayerCharacter::GetHealthPercentage() const
{
	return CurrentHealth / MaxHealth;
}

float APlayerCharacter::GetHungerPercentage() const
{
	return CurrentHunger / MaxHunger;
}

float APlayerCharacter::GetHydrationPercentage() const
{
	return CurrentHydration / MaxHydration;
}

float APlayerCharacter::GetHonorPercentage() const
{
	return CurrentHonor / MaxHonor;
}