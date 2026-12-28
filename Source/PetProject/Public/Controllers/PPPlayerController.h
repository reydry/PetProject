// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PPPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class UPPHUDComponent;
class UPPInventoryComponent;
class UPPLevelUpComponent;
class UPPPauseMenuWidget;
struct FInputActionValue;

UCLASS()
class PETPROJECT_API APPPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	APPPlayerController();

	/** Pauses the game for a menu widget, the widget itself switches the input with its desired input config */
	void PauseForMenu();

	/** Unpauses the game and gives the input back to it after the last menu is closed */
	void ResumeFromMenu();

protected:
	virtual void SetupInputComponent() override;

	virtual void BeginPlay() override;
	
	virtual void MoveInput(const FInputActionValue& InputActionValue);

	virtual void LookInput(const FInputActionValue& InputActionValue);

	virtual void Look_Gamepad(const FInputActionValue& InputActionValue);

	void OpenPauseMenu();

	void HandlePauseMenuClosed();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UPPInventoryComponent* InventoryComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UPPLevelUpComponent* LevelUpComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UPPHUDComponent* HUDComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputAction* Movement;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputAction* Look;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputAction* IA_Look_Gamepad;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputAction* PauseMenuAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = UI)
	TSubclassOf<UPPPauseMenuWidget> PauseMenuWidgetClass;

private:
	UPROPERTY()
	UPPPauseMenuWidget* PauseMenuWidget = nullptr;
};
