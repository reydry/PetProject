#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "PPInputHintWidget.generated.h"

class UBorder;
class UCommonTextBlock;
class UImage;
enum class ECommonInputType : uint8;

UENUM(BlueprintType)
enum class EPPInputHintAction : uint8
{
	Confirm,
	Back
};

/** Key of a CommonUI action and what it does. A keyboard key is shown as text in a frame, a gamepad button as an icon. */
UCLASS(Abstract)
class PETPROJECT_API UPPInputHintWidget : public UCommonUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	/** The keys are the default click and back actions from the CommonInput settings */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Hint")
	EPPInputHintAction Action = EPPInputHintAction::Confirm;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Hint")
	FText Text;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UBorder* KeyFrame;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UCommonTextBlock* KeyText;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UImage* KeyIcon;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UCommonTextBlock* HintText;

private:
	void ShowKey(ECommonInputType InputType);
};
