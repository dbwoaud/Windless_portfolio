#include "UI/ViewModel/RepairViewModel.h"

void URepairViewModel::SetEntries(const TArray<FRepairToolEntry>& newTools, const TArray<FRepairTargetEntry>& newTargets)
{
	tools = newTools;
	targets = newTargets;

	if (!GetSelectedTool())
		selectedToolUID = tools.IsEmpty() ? 0 : tools[0].instanceUID;

	BroadcastAll();
}

void URepairViewModel::SelectTool(int64 toolUID)
{
	SetField(selectedToolUID, toolUID, ERepairField::Selection);
}

const FRepairToolEntry* URepairViewModel::GetSelectedTool() const
{
	return tools.FindByPredicate([this](const FRepairToolEntry& tool) { return tool.instanceUID == selectedToolUID; });
}

bool URepairViewModel::CanRepair(int64 targetUID) const
{
	const FRepairToolEntry* tool = GetSelectedTool();
	const FRepairTargetEntry* target = targets.FindByPredicate(
		[targetUID](const FRepairTargetEntry& entry) { return entry.instanceUID == targetUID; });

	return tool && target && tool->currentCharge > 0.f && target->requiredCharge > 0.f;
}

FText URepairViewModel::GetSelectedToolText() const
{
	const FRepairToolEntry* tool = GetSelectedTool();
	if (!tool)
		return FText::GetEmpty();

	return FText::FromString(FString::Printf(TEXT("%s   %s"), *tool->toolName.ToString(), *GetAmountText(tool->currentCharge, tool->maxCharge).ToString()));
}

FText URepairViewModel::GetAmountText(float current, float maximum)
{
	return FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), current, maximum));
}