#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Items/ItemTypes.h"
#include "UI/ItemSlotView.h"
#include "InventorySlotWidget.generated.h"

class UImage;
class UInventoryComponent;
class UInventoryWidget;
class UItemDragDrop;

UCLASS(Abstract)
class WINDLESS_API UInventorySlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/* 초기화 함수 */
	virtual void InitializeSlot(UInventoryComponent* inventory, UInventoryWidget* ownerWidget); // 인벤토리와 슬롯을 초기화하는 함수
	void RefreshSlot(); // 슬롯을 갱신하는 함수

protected:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override; // 마우스 클릭 시 실행되는 함수
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override; // 마우스 진입 시 실행되는 함수
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override; // 마우스 이탈 시 실행되는 함수
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override; // 드래그 감지 시 실행되는 함수
	virtual bool NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override; // 드래그 중 실행되는 함수
	virtual void NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override; // 드래그가 영역 밖으로 나갔을 때 실행되는 함수
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override; // 드롭 시 실행되는 함수


	/* 슬롯 내용 */
	virtual int64 GetItemUID() const { return 0; } // 슬롯에 들어 있는 아이템의 UID를 반환하는 함수
	virtual EEquipSlot GetEquipSlot() const { return EEquipSlot::EES_None; } // 장비 슬롯을 반환하는 함수
	virtual void ApplyItem(const WindlessItemSlot::FItemSlotView& view) {} // 슬롯별 표시 내용을 적용하는 함수


	/* 드래그 앤 드롭 */
	virtual void SetupDrag(UItemDragDrop* op) {} // 슬롯별 드래그 정보를 설정하는 함수
	virtual bool IsDropTarget(const UItemDragDrop* op) const { return true; } // 드래그에 반응하는 슬롯인지 확인하는 함수
	virtual bool CanAcceptItem(const UItemDragDrop* op) const { return false; } // 아이템을 놓을 수 있는지 확인하는 함수
	virtual bool HandleItemDropped(const UItemDragDrop* op) { return false; } // 아이템을 놓았을 때 실행되는 함수


	/* 캐시 변수 */
	UPROPERTY()
	TObjectPtr<UInventoryComponent> owningInventory = nullptr; // 소유 인벤토리

	UPROPERTY()
	TObjectPtr<UInventoryWidget> owningInventoryWidget = nullptr; // 소유 인벤토리 위젯


	/* 바인딩 위젯 */
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> slotBackground; // 슬롯 배경

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> icon; // 아이템 아이콘

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> emptyIcon; // 빈 슬롯 표시 아이콘


	/* 설정값 */
	UPROPERTY(EditAnywhere, Category = "Slot|Color")
	FLinearColor validColor = FLinearColor(0.10f, 0.45f, 0.12f, 1.f); // 장착 가능 배경색

	UPROPERTY(EditAnywhere, Category = "Slot|Color")
	FLinearColor invalidColor = FLinearColor(0.50f, 0.08f, 0.08f, 1.f); // 장착 불가 배경색

private:
	/* 배경색 설정 */
	void SetSlotHighlight(bool bValid); // 장착 가능 여부를 배경색으로 표시하는 함수
	void ClearSlotHighlight(); // 배경색을 기본 상태로 되돌리는 함수


	/* 드래그 앤 드롭 */
	bool IsFromOwnInventory(const UItemDragDrop* op) const; // 같은 인벤토리의 드래그인지 확인하는 함수
};