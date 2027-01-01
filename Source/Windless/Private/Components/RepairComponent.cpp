#include "Components/RepairComponent.h"
#include "Components/InventoryComponent.h"
#include "Windless/DebugMacro.h"

URepairComponent::URepairComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

TArray<FRepairToolEntry> URepairComponent::GetRepairTools() const
{
	TArray<FRepairToolEntry> result;

	const UInventoryComponent* inventory = GetOwnerInventory();
	if (!inventory)
		return result;

	for (const FItemInstance& inst : inventory->GetItems())
	{
		FRepairToolEntry entry;
		if (ReadTool(inst, entry))
			result.Add(entry);
	}

	return result;
}

TArray<FRepairTargetEntry> URepairComponent::GetRepairTargets() const
{
	TArray<FRepairTargetEntry> result;

	const UInventoryComponent* inventory = GetOwnerInventory();
	if (!inventory)
		return result;

	// 장착 슬롯만 대상
	for (int32 i = static_cast<int32>(EEquipSlot::EES_Head); i < static_cast<int32>(EEquipSlot::EES_MAX); ++i)
	{
		const EEquipSlot slot = static_cast<EEquipSlot>(i);
		const int64 uid = inventory->GetEquippedInstanceUID(slot);
		if (uid == 0)
			continue;

		FRepairTargetEntry entry;
		if (!ReadTarget(inventory->FindInstance(uid), entry))
			continue;

		entry.slot = slot;
		result.Add(entry);
	}

	return result;
}

bool URepairComponent::IsRepairTool(int64 instanceUID) const
{
	const UInventoryComponent* inventory = GetOwnerInventory();
	FRepairToolEntry tool;
	return inventory && ReadTool(inventory->FindInstance(instanceUID), tool);
}

float URepairComponent::GetRequiredCharge(int64 targetUID) const
{
	const UInventoryComponent* inventory = GetOwnerInventory();
	FRepairTargetEntry target;
	return (inventory && ReadTarget(inventory->FindInstance(targetUID), target)) ? target.requiredCharge : 0.f;
}

bool URepairComponent::RepairWithTool(int64 toolUID, int64 targetUID)
{
	UInventoryComponent* inventory = GetOwnerInventory();
	if (!inventory)
		return false;

	FRepairToolEntry tool;
	FRepairTargetEntry target;
	if (!ReadTool(inventory->FindInstance(toolUID), tool) || !ReadTarget(inventory->FindInstance(targetUID), target))
		return false;

	// 충전량이 모자라면 가능한 만큼만 수리
	const float used = FMath::Min(target.requiredCharge, tool.currentCharge);
	if (used <= 0.f || !inventory->RepairItem(targetUID, used))
		return false;

	// 수리도구 충전량 차감
	const float remaining = tool.currentCharge - used;
	inventory->SetInstanceDurability(toolUID, remaining);

	UE_LOG(LogWindless, Log, TEXT("[수리] %s -> %s : 충전량 %.0f 소모 (잔여 %.0f)"),
		*tool.toolName.ToString(), *target.equipmentName.ToString(), used, remaining);

	onRepairPerformed.Broadcast(targetUID, used);

	// 충전량 소진 시 인벤토리에서 제거
	if (remaining <= 0.f)
	{
		inventory->RemoveInstance(toolUID, 1);
		onRepairToolDepleted.Broadcast(toolUID);
	}

	return true;
}

UInventoryComponent* URepairComponent::GetOwnerInventory() const
{
	return GetOwner() ? GetOwner()->FindComponentByClass<UInventoryComponent>() : nullptr;
}

bool URepairComponent::ReadTool(const FItemInstance& inst, FRepairToolEntry& outEntry) const
{
	const UInventoryComponent* inventory = GetOwnerInventory();
	const FItemData* data = inventory ? inventory->FindItemData(inst.itemId) : nullptr;
	if (!data || inst.instanceUID == 0 || data->effectType != EItemEffect::EIE_RepairTool)
		return false;

	outEntry.instanceUID = inst.instanceUID;
	outEntry.toolName = data->itemName;
	outEntry.maxCharge = (data->maxDurability > 0.f) ? data->maxDurability : GetRepairToolMaxCharge(data->grade);
	outEntry.currentCharge = (inst.currentDurability < 0.f) ? outEntry.maxCharge : inst.currentDurability;
	return true;
}

bool URepairComponent::ReadTarget(const FItemInstance& inst, FRepairTargetEntry& outEntry) const
{
	const UInventoryComponent* inventory = GetOwnerInventory();
	const FItemData* data = inventory ? inventory->FindItemData(inst.itemId) : nullptr;
	if (!data || inst.instanceUID == 0 || data->maxDurability <= 0.f)
		return false;

	outEntry.instanceUID = inst.instanceUID;
	outEntry.slot = inst.equipSlot;
	outEntry.equipmentName = data->itemName;
	outEntry.maxDurability = data->maxDurability;
	outEntry.currentDurability = (inst.currentDurability < 0.f) ? data->maxDurability : inst.currentDurability;
	outEntry.requiredCharge = FMath::Max(0.f, outEntry.maxDurability - outEntry.currentDurability);
	outEntry.bBroken = (outEntry.currentDurability <= 0.f);
	return true;
}