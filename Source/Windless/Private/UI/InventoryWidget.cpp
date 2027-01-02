#include "UI/InventoryWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/InventoryComponent.h"
#include "Components/Image.h"
#include "Components/PlayerInventoryUIComponent.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Components/PlayerHUDComponent.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "UI/ItemSlotView.h"
#include "UI/ItemSlotWidget.h"
#include "UI/ItemDragDrop.h"
#include "UI/EquipmentSlotWidget.h"
#include "UI/MyItemContextMenuWidget.h"
#include "UI/ItemSplitPopupWidget.h"
#include "UI/ItemInfoPopupWidget.h"
#include "UI/ItemHoverInfoWidget.h"
#include "UI/InventoryPopupWidget.h"
#include "UI/InventorySlotWidget.h"
#include "UI/InventoryStyle.h"
#include "UI/ItemGridWidget.h"
#include "UI/BodyPart/BodyPartSlotWidget.h"
#include "UI/ViewModel/InventoryViewModel.h"
#include "UI/ViewModel/PlayerStatusViewModel.h"

static void RefreshItemSlots(const TArray<TObjectPtr<UInventorySlotWidget>>& slots)
{
	for (UInventorySlotWidget* slot : slots)
	{
		if (slot)
			slot->RefreshSlot();
	}
}

void UInventoryWidget::BindStatusViewModel(UPlayerStatusViewModel* viewModel)
{
	if (viewModel)
	{
		statTexts.Reset();
		for (int32 index = 0; index < 4; ++index)
			statTexts.Add(Cast<UTextBlock>(GetWidgetFromName(*FString::Printf(TEXT("WI_Stat%d"), index))));
	}

	UWindlessViewModel::Rebind(statusViewModel, viewModel, statusChangedHandle, this, &UInventoryWidget::HandleStatusChanged);
}

void UInventoryWidget::SetStatText(int32 index, const FText& text)
{
	if (statTexts.IsValidIndex(index) && statTexts[index])
		statTexts[index]->SetText(text);
}

void UInventoryWidget::OpenContextMenu(UInventoryComponent* inventory, int64 uid, EEquipSlot slot, const FVector2D& screenPos)
{
	if (UMyItemContextMenuWidget* popup = Cast<UMyItemContextMenuWidget>(OpenPopup(contextMenuClass, inventory, uid)))
		popup->SetupContextMenu(slot, screenPos);
}

void UInventoryWidget::OpenSplitPopup(UInventoryComponent* inventory, int64 uid, int32 targetX, int32 targetY, bool bRotated)
{
	if (UItemSplitPopupWidget* popup = Cast<UItemSplitPopupWidget>(OpenPopup(splitPopupClass, inventory, uid)))
		popup->SetupPopup(targetX, targetY, bRotated);
}

void UInventoryWidget::OpenInfoPopup(UInventoryComponent* inventory, int64 uid)
{
	if (UItemInfoPopupWidget* popup = Cast<UItemInfoPopupWidget>(OpenPopup(infoPopupClass, inventory, uid)))
		popup->SetupInfo();
}

bool UInventoryWidget::ToggleEquipHoveredItem()
{
	const FItemInstance inst = owningInventory->FindInstance(hoveredUID);
	const FItemData* data = owningInventory->FindItemData(inst.itemId);
	if (!data)
		return false;

	switch (data->category)
	{
	case EItemCategory::EIC_Equipment: // 장비 아이템
		if (inst.bIsEquipped)
			owningInventory->UnequipSlot(inst.equipSlot);
		else
			owningInventory->EquipItem(hoveredUID);
		return true;

	case EItemCategory::EIC_Consumable: // 소모품 아이템
		owningInventory->QuickEquipToQuickSlot(hoveredUID);
		return true;

	default:
		return false;
	}
}

UInventoryPopupWidget* UInventoryWidget::OpenPopup(TSubclassOf<UInventoryPopupWidget> popupClass, UInventoryComponent* inventory, int64 uid)
{
	if (!popupClass || !inventory || uid == 0)
		return nullptr;

	CloseAllPopups();

	activePopup = CreateWidget<UInventoryPopupWidget>(GetOwningPlayer(), popupClass);
	if (!activePopup)
		return nullptr;

	activePopup->SetTarget(this, inventory, uid);
	activePopup->AddToViewport(popupZOrder);
	activePopup->SetKeyboardFocus();
	return activePopup;
}

void UInventoryWidget::ClosePopup(UInventoryPopupWidget* popup)
{
	if (!activePopup || activePopup != popup)
		return;

	activePopup->RemoveFromParent();
	activePopup = nullptr;
	SetKeyboardFocus();
}

void UInventoryWidget::CloseAllPopups()
{
	CancelHoverInfo();
	ClosePopup(activePopup);
}

bool UInventoryWidget::IsAnyPopupOpen() const
{
	return activePopup != nullptr;
}

void UInventoryWidget::SetHoveredItem(UInventoryComponent* inventory, int64 uid)
{
	hoveredInventory = inventory;
	hoveredUID = uid;
}

void UInventoryWidget::BeginHoverInfo(UInventoryComponent* inventory, int64 uid)
{
	CancelHoverInfo();

	if (uid == 0 || !inventory || !hoverInfoClass || IsAnyPopupOpen())
		return;

	pendingHoverInventory = inventory;
	pendingHoverUID = uid;

	if (hoverInfoDelay <= 0.f)
	{
		ShowHoverInfo();
		return;
	}

	UWorld* world = GetWorld();
	if (!world)
		return;

	world->GetTimerManager().SetTimer(hoverInfoTimer, this, &UInventoryWidget::ShowHoverInfo, hoverInfoDelay, false);
}

void UInventoryWidget::CancelHoverInfo()
{
	if (UWorld* world = GetWorld())
		world->GetTimerManager().ClearTimer(hoverInfoTimer);

	pendingHoverInventory = nullptr;
	pendingHoverUID = 0;
	CloseHoverInfo();
}

void UInventoryWidget::SetStorageInventory(UInventoryComponent* storage)
{
	if (inventoryViewModel)
		inventoryViewModel->SetStorageInventory(storage);
}

void UInventoryWidget::RefreshAllGrids()
{
	if (playerGrid)
		playerGrid->RefreshGrid();

	if (storageGrid && inventoryViewModel && inventoryViewModel->GetStorageInventory())
		storageGrid->RefreshGrid();
}

float UInventoryWidget::GetCellSize() const
{
	return playerGrid ? playerGrid->GetCellSize() : 48.f;
}

void UInventoryWidget::HideAllPlacementHighlights()
{
	if (playerGrid)
		playerGrid->HidePlacementHighlight();

	if (storageGrid)
		storageGrid->HidePlacementHighlight();
}

bool UInventoryWidget::RequestQuickTransfer(UInventoryComponent* source, int64 instanceUID)
{
	UInventoryComponent* target = GetQuickTransferTarget(source);
	if (!target)
		return false;

	CancelHoverInfo();
	return source->QuickTransferTo(target, instanceUID);
}

UInventoryComponent* UInventoryWidget::GetQuickTransferTarget(UInventoryComponent* source) const
{
	return inventoryViewModel ? inventoryViewModel->GetTransferTarget(source) : nullptr;
}

void UInventoryWidget::BeginConsumableDrag(UItemDragDrop* op)
{
	if (!op || !owningInventory)
		return;

	if (op->sourceInventory != owningInventory) // 창고 아이템은 부위 사용 불가
		return;

	if (!owningInventory->RequiresBodyPartSelection(op->instanceUID)) // 부위 지정 아이템만 대상
		return;

	op->OnDrop.AddDynamic(this, &UInventoryWidget::HandleConsumableDragEnded);
	op->OnDragCancelled.AddDynamic(this, &UInventoryWidget::HandleConsumableDragEnded);

	SetBodyPartModeActive(true);
}

void UInventoryWidget::SetBodyPartModeActive(bool bActive)
{
	if (bBodyPartModeActive == bActive)
		return;

	bBodyPartModeActive = bActive;

	if (equipSlotPanel)
		equipSlotPanel->SetVisibility(bActive ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);

	if (bodyPartPanel)
		bodyPartPanel->SetVisibility(bActive ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

	if (!bActive)
	{
		for (UBodyPartSlotWidget* slot : bodyPartSlots)
		{
			if (slot)
				slot->ClearHighlight();
		}
	}
}

void UInventoryWidget::HandleStatusChanged(uint8 field)
{
	if (!statusViewModel)
		return;

	switch (static_cast<EPlayerStatusField>(field))
	{
	case EPlayerStatusField::Health:
		SetStatText(0, statusViewModel->GetHealthText());
		break;

	case EPlayerStatusField::Stamina:
		SetStatText(1, statusViewModel->GetStamina().GetText());
		break;

	case EPlayerStatusField::Chaos:
		SetStatText(2, statusViewModel->GetChaos().GetText());
		break;

	case EPlayerStatusField::MoltStones:
		SetStatText(3, statusViewModel->GetMoltStonesText());
		break;

	default:
		break;
	}
}

void UInventoryWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	WindlessInventoryStyle::Apply(this);

	inventoryViewModel = NewObject<UInventoryViewModel>(this);
	inventoryViewModel->onFieldChanged.AddUObject(this, &UInventoryWidget::HandleInventoryFieldChanged);
	inventoryViewModel->onPendingAdded.BindUObject(this, &UInventoryWidget::ScheduleInventoryRefresh);
}

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SetVisibility(ESlateVisibility::Visible);
	SetIsFocusable(true);
	SetKeyboardFocus();

	if (const APawn* pawn = GetOwningPlayerPawn())
	{
		owningInventory = pawn->FindComponentByClass<UInventoryComponent>();

		if (const UPlayerHUDComponent* playerHUD = pawn->FindComponentByClass<UPlayerHUDComponent>())
			BindStatusViewModel(playerHUD->GetStatusViewModel());
	}

	if (!owningInventory || !inventoryViewModel)
		return;

	inventoryViewModel->SetPlayerInventory(owningInventory);

	if (playerGrid)
		playerGrid->InitializeGrid(owningInventory, this);

	UInventoryComponent* storage = inventoryViewModel->GetStorageInventory();
	if (storagePanel)
		storagePanel->SetVisibility(storage ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

	if (storageGrid && storage)
		storageGrid->InitializeGrid(storage, this);

	CollectItemSlots();
	CollectBodyPartSlots();
	SetBodyPartModeActive(false);
}

void UInventoryWidget::NativeDestruct()
{
	CloseAllPopups();
	SetBodyPartModeActive(false);

	if (inventoryViewModel)
		inventoryViewModel->Disconnect();

	BindStatusViewModel(nullptr);

	Super::NativeDestruct();
}

FReply UInventoryWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}

FReply UInventoryWidget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}

FReply UInventoryWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Tab) // 가방 창 
	{
		APawn* pawn = GetOwningPlayerPawn();
		UPlayerInventoryUIComponent* inventoryUI = pawn ? pawn->FindComponentByClass<UPlayerInventoryUIComponent>() : nullptr;
		if (inventoryUI && !InKeyEvent.IsRepeat() && !IsAnyPopupOpen())
			inventoryUI->Close();
		return FReply::Handled();
	}

	if (IsAnyPopupOpen())
	{
		if (InKeyEvent.GetKey() == EKeys::Escape)
			CloseAllPopups();

		return FReply::Handled();
	}

	if (!owningInventory || !hoveredInventory || hoveredUID == 0)
		return Super::NativeOnKeyDown(InGeometry, InKeyEvent);

	const FKey key = InKeyEvent.GetKey();
	const bool bPlayerItem = (hoveredInventory == owningInventory);

	if (key == EKeys::F && bPlayerItem && ToggleEquipHoveredItem()) // 장착 / 해제
		return FReply::Handled();

	if (key == EKeys::Q && bPlayerItem) // 버리기
	{
		owningInventory->DropItem(hoveredUID);
		return FReply::Handled();
	}

	if (key == EKeys::R) // 회전
	{
		hoveredInventory->RotateItem(hoveredUID);
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UInventoryWidget::HandleInventoryFieldChanged(uint8 field)
{
	switch (static_cast<EInventoryField>(field))
	{
	case EInventoryField::PlayerItems:
		if (playerGrid)
			playerGrid->RefreshGrid();
		break;

	case EInventoryField::StorageItems:
		if (storageGrid)
			storageGrid->RefreshGrid();
		break;

	case EInventoryField::Equipment:
		RefreshItemSlots(equipmentSlots);
		break;

	case EInventoryField::QuickSlots:
		RefreshItemSlots(consumableSlots);
		break;

	case EInventoryField::Storage:
		RefreshStoragePanel();
		break;

	default:
		break;
	}
}

void UInventoryWidget::ScheduleInventoryRefresh()
{
	if (UWorld* world = GetWorld())
		world->GetTimerManager().SetTimerForNextTick(this, &UInventoryWidget::RefreshPendingFields);
}

void UInventoryWidget::RefreshPendingFields()
{
	if (!inventoryViewModel || !inventoryViewModel->HasPendingFields())
		return;

	CancelHoverInfo();
	inventoryViewModel->FlushPendingFields();

	if (activePopup && !activePopup->HasValidTarget())
		ClosePopup(activePopup);
}

void UInventoryWidget::HandleConsumableDragEnded(UDragDropOperation* operation)
{
	SetBodyPartModeActive(false);
}

void UInventoryWidget::CollectItemSlots()
{
	equipmentSlots.Empty();
	consumableSlots.Empty();
	if (!WidgetTree || !owningInventory)
		return;

	WidgetTree->ForEachWidget([this](UWidget* widget)
		{
			UInventorySlotWidget* slot = Cast<UInventorySlotWidget>(widget);
			if (!slot)
				return;

			slot->InitializeSlot(owningInventory, this);
			if (slot->IsA<UEquipmentSlotWidget>())
				equipmentSlots.Add(slot);
			else
				consumableSlots.Add(slot);
		});
}

void UInventoryWidget::CollectBodyPartSlots()
{
	bodyPartSlots.Empty();
	if (!WidgetTree || !owningInventory)
		return;

	const APawn* pawn = GetOwningPlayerPawn();
	const UPlayerHUDComponent* playerHUD = pawn ? pawn->FindComponentByClass<UPlayerHUDComponent>() : nullptr;
	UBodyStatusViewModel* bodyStatus = playerHUD ? playerHUD->GetBodyStatusViewModel() : nullptr;

	WidgetTree->ForEachWidget([this, bodyStatus](UWidget* widget)
		{
			if (UBodyPartSlotWidget* slot = Cast<UBodyPartSlotWidget>(widget))
			{
				slot->InitializeSlot(owningInventory, bodyStatus, this);
				bodyPartSlots.Add(slot);
			}
		});
}

void UInventoryWidget::ShowHoverInfo()
{
	if (!pendingHoverInventory || !hoverInfoClass || pendingHoverUID == 0 || IsAnyPopupOpen())
		return;

	if (!pendingHoverInventory->FindInstance(pendingHoverUID).IsValid())
		return;

	CloseHoverInfo();

	hoverInfo = CreateWidget<UItemHoverInfoWidget>(GetOwningPlayer(), hoverInfoClass);
	if (!hoverInfo)
		return;

	UBorder* detail = Cast<UBorder>(GetWidgetFromName(TEXT("WI_Detail")));
	if (detail)
	{
		hoverInfo->SetDocked(true);
		detail->SetContent(hoverInfo);

		UTexture2D* detailTexture = WindlessItemSlot::ReadView(pendingHoverInventory, pendingHoverUID).icon;
		UImage* detailIcon = Cast<UImage>(GetWidgetFromName(TEXT("WI_DetailIcon")));
		if (detailIcon && detailTexture)
		{
			detailIcon->SetBrushFromTexture(detailTexture);
			detailIcon->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		if (UWidget* hint = GetWidgetFromName(TEXT("WI_DetailHint")))
			hint->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
		hoverInfo->AddToViewport(popupZOrder + 2);

	if (!hoverInfo->SetupInfo(pendingHoverInventory, pendingHoverUID))
		CancelHoverInfo();
}

void UInventoryWidget::CloseHoverInfo()
{
	if (!hoverInfo)
		return;

	hoverInfo->RemoveFromParent();
	hoverInfo = nullptr;

	if (UWidget* detailIcon = GetWidgetFromName(TEXT("WI_DetailIcon")))
		detailIcon->SetVisibility(ESlateVisibility::Collapsed);
	if (UWidget* hint = GetWidgetFromName(TEXT("WI_DetailHint")))
		hint->SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UInventoryWidget::RefreshStoragePanel()
{
	UInventoryComponent* storage = inventoryViewModel ? inventoryViewModel->GetStorageInventory() : nullptr;

	if (storagePanel)
		storagePanel->SetVisibility(storage ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

	if (storageGrid)
		storageGrid->InitializeGrid(storage, this);
}


