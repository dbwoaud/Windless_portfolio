#include "UI/ItemSplitPopupWidget.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/InventoryComponent.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"

void UItemSplitPopupWidget::SetupPopup(int32 inTargetX, int32 inTargetY, bool bInRotated)
{
	targetX = inTargetX;
	targetY = inTargetY;
	bTargetRotated = bInRotated;

	const FItemData* data = FindTargetData();
	if (!data)
	{
		ClosePopup();
		return;
	}

	const int32 stackCount = owningInventory->FindInstance(targetUID).currentStackCount;
	maxSplitAmount = FMath::Max(1, stackCount - 1);

	if (headerText)
		headerText->SetText(data->itemName);

	if (amountSlider)
	{
		amountSlider->SetMinValue(1.f);
		amountSlider->SetMaxValue(static_cast<float>(maxSplitAmount));
		amountSlider->SetStepSize(1.f);
	}

	SetSplitAmount(stackCount / 2);
}

void UItemSplitPopupWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (amountSlider)
		amountSlider->OnValueChanged.AddDynamic(this, &UItemSplitPopupWidget::HandleSliderChanged);
	if (confirmButton)
		confirmButton->OnClicked.AddDynamic(this, &UItemSplitPopupWidget::HandleConfirmClicked);
	if (cancelButton)
		cancelButton->OnClicked.AddDynamic(this, &UItemSplitPopupWidget::ClosePopup);
	if (minusButton)
		minusButton->OnClicked.AddDynamic(this, &UItemSplitPopupWidget::HandleMinusClicked);
	if (plusButton)
		plusButton->OnClicked.AddDynamic(this, &UItemSplitPopupWidget::HandlePlusClicked);
}

FReply UItemSplitPopupWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Enter)
	{
		HandleConfirmClicked();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

UWidget* UItemSplitPopupWidget::GetPopupPanel() const
{
	return popupBorder;
}

void UItemSplitPopupWidget::HandleSliderChanged(float value)
{
	splitAmount = FMath::Clamp(FMath::RoundToInt(value), 1, maxSplitAmount);
	RefreshAmountText();
}

void UItemSplitPopupWidget::HandleMinusClicked()
{
	SetSplitAmount(splitAmount - 1);
}

void UItemSplitPopupWidget::HandlePlusClicked()
{
	SetSplitAmount(splitAmount + 1);
}

void UItemSplitPopupWidget::HandleConfirmClicked()
{
	if (!owningInventory)
	{
		ClosePopup();
		return;
	}

	const bool bPositioned = (targetX >= 0 && targetY >= 0);
	const bool bCanSplit = bPositioned
		? owningInventory->CanSplitStackAt(targetUID, splitAmount, targetX, targetY, bTargetRotated)
		: owningInventory->CanSplitStack(targetUID, splitAmount);

	if (!bCanSplit)
		return;

	const bool bSucceeded = bPositioned
		? owningInventory->SplitStack(targetUID, splitAmount, targetX, targetY, bTargetRotated)
		: owningInventory->SplitStackAuto(targetUID, splitAmount);

	if (bSucceeded)
		ClosePopup();
}

void UItemSplitPopupWidget::SetSplitAmount(int32 amount)
{
	splitAmount = FMath::Clamp(amount, 1, maxSplitAmount);
	if (amountSlider)
		amountSlider->SetValue(static_cast<float>(splitAmount));

	RefreshAmountText();
}

void UItemSplitPopupWidget::RefreshAmountText()
{
	if (!amountText || !owningInventory)
		return;

	const FItemInstance inst = owningInventory->FindInstance(targetUID);
	amountText->SetText(FText::FromString(FString::Printf(TEXT("%d  /  %d"), splitAmount, inst.currentStackCount)));
}