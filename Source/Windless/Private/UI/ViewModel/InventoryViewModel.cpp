#include "UI/ViewModel/InventoryViewModel.h"
#include "Components/InventoryComponent.h"

void UInventoryViewModel::SetPlayerInventory(UInventoryComponent* inventory)
{
	if (playerInventory == inventory)
		return;

	UnbindPlayer();
	playerInventory = inventory;
	if (!playerInventory)
		return;

	playerInventory->OnInventoryChanged.AddUniqueDynamic(this, &UInventoryViewModel::HandlePlayerInventoryChanged);
	playerInventory->OnEquipmentChanged.AddUniqueDynamic(this, &UInventoryViewModel::HandlePlayerEquipmentChanged);
	playerInventory->OnQuickSlotChanged.AddUniqueDynamic(this, &UInventoryViewModel::HandlePlayerQuickSlotChanged);
}

void UInventoryViewModel::SetStorageInventory(UInventoryComponent* inventory)
{
	if (storageInventory == inventory)
		return;

	UnbindStorage();
	storageInventory = inventory;
	if (storageInventory)
		storageInventory->OnInventoryChanged.AddUniqueDynamic(this, &UInventoryViewModel::HandleStorageInventoryChanged);

	onFieldChanged.Broadcast(static_cast<uint8>(EInventoryField::Storage));
}

void UInventoryViewModel::Disconnect()
{
	UnbindPlayer();
	UnbindStorage();
	playerInventory = nullptr;
	storageInventory = nullptr;
	pendingMask = 0;
}

void UInventoryViewModel::FlushPendingFields()
{
	const uint8 flushMask = pendingMask;
	pendingMask = 0;

	for (uint8 field = 0; field < GetFieldCount(); ++field)
	{
		if (flushMask & (1 << field))
			onFieldChanged.Broadcast(field);
	}
}

UInventoryComponent* UInventoryViewModel::GetTransferTarget(const UInventoryComponent* source) const
{
	if (!source || !storageInventory)
		return nullptr;

	if (source == playerInventory)
		return storageInventory;

	if (source == storageInventory)
		return playerInventory;

	return nullptr;
}

void UInventoryViewModel::UnbindPlayer()
{
	if (!playerInventory)
		return;

	playerInventory->OnInventoryChanged.RemoveDynamic(this, &UInventoryViewModel::HandlePlayerInventoryChanged);
	playerInventory->OnEquipmentChanged.RemoveDynamic(this, &UInventoryViewModel::HandlePlayerEquipmentChanged);
	playerInventory->OnQuickSlotChanged.RemoveDynamic(this, &UInventoryViewModel::HandlePlayerQuickSlotChanged);
}

void UInventoryViewModel::UnbindStorage()
{
	if (storageInventory)
		storageInventory->OnInventoryChanged.RemoveDynamic(this, &UInventoryViewModel::HandleStorageInventoryChanged);
}

void UInventoryViewModel::MarkPending(EInventoryField field)
{
	const bool bWasEmpty = (pendingMask == 0);
	pendingMask = static_cast<uint8>(pendingMask | (1 << static_cast<uint8>(field)));

	if (bWasEmpty)
		onPendingAdded.ExecuteIfBound();
}

void UInventoryViewModel::HandlePlayerInventoryChanged()
{
	MarkPending(EInventoryField::PlayerItems);
	MarkPending(EInventoryField::Equipment);
	MarkPending(EInventoryField::QuickSlots);
}

void UInventoryViewModel::HandlePlayerEquipmentChanged()
{
	MarkPending(EInventoryField::PlayerItems);
	MarkPending(EInventoryField::Equipment);
}

void UInventoryViewModel::HandlePlayerQuickSlotChanged(EQuickSlot quickSlot)
{
	MarkPending(EInventoryField::PlayerItems);
	MarkPending(EInventoryField::QuickSlots);
}

void UInventoryViewModel::HandleStorageInventoryChanged()
{
	MarkPending(EInventoryField::StorageItems);
}
