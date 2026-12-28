#include "UI/SavePoint/RepairTargetRowWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "UI/SavePoint/RepairWidget.h"
#include "UI/ViewModel/RepairViewModel.h"

void URepairTargetRowWidget::Setup(const FRepairTargetEntry& entry, URepairWidget* owner)
{
	ownerWidget = owner;
	targetUID = entry.instanceUID;

	if (nameText)
		nameText->SetText(entry.equipmentName);

	if (durabilityText)
	{
		FString text = URepairViewModel::GetAmountText(entry.currentDurability, entry.maxDurability).ToString();
		if (entry.bBroken)
			text += brokenSuffix.ToString();
		durabilityText->SetText(FText::FromString(text));
	}

	if (durabilityBar)
	{
		durabilityBar->SetPercent(entry.GetDurabilityPercent());
		durabilityBar->SetFillColorAndOpacity(entry.bBroken ? brokenBarColor : normalBarColor);
	}
}

void URepairTargetRowWidget::SetRepairEnabled(bool bEnabled)
{
	if (repairButton)
		repairButton->SetIsEnabled(bEnabled);
}

void URepairTargetRowWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (repairButton)
		repairButton->OnClicked.AddDynamic(this, &URepairTargetRowWidget::HandleRepairClicked);
}

void URepairTargetRowWidget::HandleRepairClicked()
{
	if (ownerWidget)
		ownerWidget->RepairTarget(targetUID);
}
