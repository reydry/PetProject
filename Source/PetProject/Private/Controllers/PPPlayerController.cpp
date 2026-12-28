// Fill out your copyright notice in the Description page of Project Settings.


#include "Controllers/PPPlayerController.h"
#include "GameFramework/Pawn.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/InputSettings.h"
#include "PPInventoryComponent.h"
#include "Components/PPHUDComponent.h"
#include "Components/PPLevelUpComponent.h"
#include "Blueprint/UserWidget.h"
#include "Input/CommonUIActionRouterBase.h"
#include "UI/PPPauseMenuWidget.h"

namespace
{
	constexpr int32 PauseMenuWidgetZOrder = 100;
}

APPPlayerController::APPPlayerController()
{
	bShowMouseCursor = true;

	InventoryComponent = CreateDefaultSubobject<UPPInventoryComponent>(TEXT("PPInventory"));
	LevelUpComponent = CreateDefaultSubobject<UPPLevelUpComponent>(TEXT("PPLevelUp"));
	HUDComponent = CreateDefaultSubobject<UPPHUDComponent>(TEXT("PPHUD"));
}

void APPPlayerController::BeginPlay()
{
	Super::BeginPlay();

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	if (IsValid(Subsystem))
	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}
}

void APPPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);

	if (IsValid(EnhancedInputComponent))
	{
		EnhancedInputComponent->BindAction(Movement, ETriggerEvent::Triggered, this, &ThisClass::MoveInput);
		EnhancedInputComponent->BindAction(Look, ETriggerEvent::Triggered, this, &ThisClass::LookInput);
		EnhancedInputComponent->BindAction(IA_Look_Gamepad, ETriggerEvent::Triggered, this, &ThisClass::Look_Gamepad);
		EnhancedInputComponent->BindAction(PauseMenuAction, ETriggerEvent::Started, this, &ThisClass::OpenPauseMenu);
	}
}

void APPPlayerController::PauseForMenu()
{
	// The menu takes the focus, so the game would never see the release of a button that is held now
	FlushPressedKeys();
	SetPause(true);
}

void APPPlayerController::ResumeFromMenu()
{
	SetPause(false);

	// There is no gameplay widget that would bring the game input back, so it is restored here
	if (UCommonUIActionRouterBase* ActionRouter = ULocalPlayer::GetSubsystem<UCommonUIActionRouterBase>(GetLocalPlayer()))
	{
		ActionRouter->SetActiveUIInputConfig(FUIInputConfig(ECommonInputMode::Game, EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown), this);
	}
}

void APPPlayerController::OpenPauseMenu()
{
	// The level up window pauses the game too
	if (IsPaused() || !IsValid(PauseMenuWidgetClass))
	{
		return;
	}

	PauseMenuWidget = CreateWidget<UPPPauseMenuWidget>(this, PauseMenuWidgetClass);

	if (!IsValid(PauseMenuWidget))
	{
		return;
	}

	PauseMenuWidget->OnDeactivated().AddUObject(this, &ThisClass::HandlePauseMenuClosed);
	PauseMenuWidget->AddToViewport(PauseMenuWidgetZOrder);

	PauseForMenu();
	HUDComponent->SetHUDVisible(false);
	PauseMenuWidget->ActivateWidget();
}

void APPPlayerController::HandlePauseMenuClosed()
{
	PauseMenuWidget->OnDeactivated().RemoveAll(this);
	PauseMenuWidget->RemoveFromParent();
	PauseMenuWidget = nullptr;

	HUDComponent->SetHUDVisible(true);
	ResumeFromMenu();
}

void APPPlayerController::MoveInput(const FInputActionValue& InputActionValue)
{
	APawn* MyPawn = GetPawn<APawn>();

	if (!IsValid(MyPawn))
	{
		return;
	}

	const FVector2D Value = InputActionValue.Get<FVector2D>();
	const FRotator MovementRotation(0.0f, GetControlRotation().Yaw, 0.0f);

	if (Value.X != 0.0f)
	{
		const FVector MovementDirection = MovementRotation.RotateVector(FVector::RightVector);
		MyPawn->AddMovementInput(MovementDirection, Value.X);
	}

	if (Value.Y != 0.0f)
	{
		const FVector MovementDirection = MovementRotation.RotateVector(FVector::ForwardVector);
		MyPawn->AddMovementInput(MovementDirection, Value.Y);
	}
}

void APPPlayerController::LookInput(const FInputActionValue& InputActionValue)
{
	FHitResult Hit;
	FRotator CursorRotation(FRotator::ZeroRotator);
	APawn* MyPawn = Cast<APawn>(GetPawn());

	if (IsValid(MyPawn))
	{
		GetHitResultUnderCursorByChannel(ETraceTypeQuery::TraceTypeQuery1, false, Hit);
	
		CursorRotation.Yaw = UKismetMathLibrary::FindLookAtRotation(MyPawn->GetActorLocation(), Hit.Location).Yaw;
		MyPawn->SetActorRotation(CursorRotation);
	}
}

void APPPlayerController::Look_Gamepad(const FInputActionValue& InputActionValue)
{
	APawn* MyPawn = Cast<APawn>(GetPawn());

	if (!IsValid(MyPawn))
	{
		return;
	}

	FVector2D Direction = InputActionValue.Get<FVector2D>();
	float angle = FMath::Atan2(Direction.X, -Direction.Y) * 180 / PI;
	
	MyPawn->SetActorRotation(FRotator(0.0f, angle, 0.f));
}
