#include "UI/SavePoint/RepairWidget.h"
#include "Components/PanelWidget.h"
#include "Components/RepairComponent.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBoxSlot.h"
#include "GameFramework/Pawn.h"
#include "UI/SavePoint/RepairTargetRowWidget.h"
#include "UI/SavePoint/RepairToolRowWidget.h"
#include "UI/ViewModel/RepairViewModel.h"

void URepairWidget::SelectTool(int64 toolUID)
{
	if (repairViewModel)
		repairViewModel->SelectTool(toolUID);
}

bool URepairWidget::RepairTarget(int64 targetUID)
{
	URepairComponent* repair = GetRepairComponent();
	if (!repair || !repairViewModel || !repairViewModel->GetSelectedTool())
		return false;

	const bool bSuccess = repair->RepairWithTool(repairViewModel->GetSelectedToolUID(), targetUID);
	if (bSuccess)
		OnRepairSucceededBP();

	RefreshDisplay();
	return bSuccess;
}

void URepairWidget::RefreshDisplay()
{
	const URepairComponent* repair = GetRepairComponent();
	if (repair && repairViewModel)
		repairViewModel->SetEntries(repair->GetRepairTools(), repair->GetRepairTargets());
}

void URepairWidget::NativeConstruct()
{
	Super::NativeConstruct();

	RefreshDisplay();
}

void URepairWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	repairViewModel = NewObject<URepairViewModel>(this);
	repairViewModel->onFieldChanged.AddUObject(this, &URepairWidget::HandleRepairFieldChanged);
}

void URepairWidget::HandleRepairFieldChanged(uint8 field)
{
	switch (static_cast<ERepairField>(field))
	{
	case ERepairField::Tools:
		RebuildToolList();
		break;

	case ERepairField::Targets:
		RebuildTargetList();
		break;

	case ERepairField::Selection:
		RefreshSelection();
		break;

	default:
		break;
	}
}

URepairComponent* URepairWidget::GetRepairComponent() const
{
	APawn* pawn = GetOwningPlayerPawn();
	return pawn ? pawn->FindComponentByClass<URepairComponent>() : nullptr;
}

void URepairWidget::RebuildToolList()
{
	if (!toolList || !repairViewModel)
		return;

	toolList->ClearChildren();
	toolRows.Reset();

	if (!toolRowClass)
		return;

	const TArray<FRepairToolEntry>& tools = repairViewModel->GetTools();
	for (const FRepairToolEntry& entry : tools)
	{
		URepairToolRowWidget* row = CreateWidget<URepairToolRowWidget>(GetOwningPlayer(), toolRowClass);
		if (!row)
			continue;

		row->Setup(entry, this);
		if (UVerticalBoxSlot* boxSlot = Cast<UVerticalBoxSlot>(toolList->AddChild(row)))
			boxSlot->SetPadding(toolRowPadding);

		toolRows.Add(row);
	}

	if (emptyToolText)
		emptyToolText->SetVisibility(tools.IsEmpty() ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void URepairWidget::RebuildTargetList()
{
	if (!targetList || !repairViewModel)
		return;

	targetList->ClearChildren();
	targetRows.Reset();

	if (!targetRowClass)
		return;

	const TArray<FRepairTargetEntry>& targets = repairViewModel->GetTargets();
	for (const FRepairTargetEntry& entry : targets)
	{
		URepairTargetRowWidget* row = CreateWidget<URepairTargetRowWidget>(GetOwningPlayer(), targetRowClass);
		if (!row)
			continue;

		row->Setup(entry, this);
		if (UVerticalBoxSlot* boxSlot = Cast<UVerticalBoxSlot>(targetList->AddChild(row)))
			boxSlot->SetPadding(targetRowPadding);

		targetRows.Add(row);
	}

	if (emptyTargetText)
		emptyTargetText->SetVisibility(targets.IsEmpty() ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void URepairWidget::RefreshSelection()
{
	if (!repairViewModel)
		return;

	for (URepairToolRowWidget* row : toolRows)
	{
		if (row)
			row->SetSelected(row->GetToolUID() == repairViewModel->GetSelectedToolUID());
	}

	for (URepairTargetRowWidget* row : targetRows)
	{
		if (row)
			row->SetRepairEnabled(repairViewModel->CanRepair(row->GetTargetUID()));
	}

	if (selectedToolText)
		selectedToolText->SetText(repairViewModel->GetSelectedToolText());
}
