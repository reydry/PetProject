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
#include "Engine/GameInstance.h"
#include "UI/Menu/PPConfirmExitWidget.h"
#include "UI/Menu/PPMenuSubsystem.h"
#include "UI/PPPauseMenuWidget.h"
#include "UI/ViewModels/PPPauseMenuViewModel.h"

namespace
{
	constexpr int32 PauseMenuWidgetZOrder = 100;
	constexpr int32 ConfirmExitWidgetZOrder = 101;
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

	if (const UPPMenuSubsystem* MenuSubsystem = UGameInstance::GetSubsystem<UPPMenuSubsystem>(GetGameInstance()))
	{
		PauseMenuViewModel = MenuSubsystem->GetPauseMenuViewModel();
		PauseMenuViewModel->OnResumeRequested.AddUObject(this, &ThisClass::HandleResumeRequested);
		PauseMenuViewModel->OnExitToMenuRequested.AddUObject(this, &ThisClass::HandleExitToMenuRequested);
		PauseMenuViewModel->OnCancelExitRequested.AddUObject(this, &ThisClass::CloseConfirmExit);
	}

	// The main menu leaves its mouse capture mode to the level that it opens
	RestoreGameInput();
}

void APPPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(PauseMenuViewModel))
	{
		PauseMenuViewModel->OnResumeRequested.RemoveAll(this);
		PauseMenuViewModel->OnExitToMenuRequested.RemoveAll(this);
		PauseMenuViewModel->OnCancelExitRequested.RemoveAll(this);
	}

	Super::EndPlay(EndPlayReason);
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
	RestoreGameInput();
}

void APPPlayerController::RestoreGameInput()
{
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

void APPPlayerController::HandleResumeRequested()
{
	if (IsValid(PauseMenuWidget))
	{
		PauseMenuWidget->DeactivateWidget();
	}
}

void APPPlayerController::HandleExitToMenuRequested()
{
	if (!IsValid(ConfirmExitWidgetClass))
	{
		PauseMenuViewModel->ConfirmExit();
		return;
	}

	if (IsValid(ConfirmExitWidget))
	{
		return;
	}

	ConfirmExitWidget = CreateWidget<UPPConfirmExitWidget>(this, ConfirmExitWidgetClass);

	if (IsValid(ConfirmExitWidget))
	{
		ConfirmExitWidget->AddToViewport(ConfirmExitWidgetZOrder);
		ConfirmExitWidget->ActivateWidget();
	}
}

void APPPlayerController::CloseConfirmExit()
{
	if (IsValid(ConfirmExitWidget))
	{
		ConfirmExitWidget->DeactivateWidget();
		ConfirmExitWidget->RemoveFromParent();
		ConfirmExitWidget = nullptr;
	}
}

void APPPlayerController::HandlePauseMenuClosed()
{
	CloseConfirmExit();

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
