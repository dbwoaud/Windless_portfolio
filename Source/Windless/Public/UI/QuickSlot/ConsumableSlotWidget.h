#pragma once

#include "CoreMinimal.h"
#include "Items/QuickSlotTypes.h"
#include "UI/InventorySlotWidget.h"
#include "ConsumableSlotWidget.generated.h"

class UTextBlock;

UCLASS()
class WINDLESS_API UConsumableSlotWidget : public UInventorySlotWidget
{
	GENERATED_BODY()

public:
	/* 초기화 함수 */
	virtual void InitializeSlot(UInventoryComponent* inventory, UInventoryWidget* ownerWidget) override; // 인벤토리와 슬롯을 초기화하는 함수

protected:
	/* 슬롯 내용 */
	virtual int64 GetItemUID() const override; // 등록된 아이템의 UID를 반환하는 함수
	virtual void ApplyItem(const WindlessItemSlot::FItemSlotView& view) override; // 수량을 적용하는 함수


	/* 드래그 앤 드롭 */
	virtual void SetupDrag(UItemDragDrop* op) override; // 퀵슬롯의 드래그 정보를 설정하는 함수
	virtual bool IsDropTarget(const UItemDragDrop* op) const override; // 드래그에 반응하는 슬롯인지 확인하는 함수
	virtual bool CanAcceptItem(const UItemDragDrop* op) const override; // 퀵슬롯에 등록할 수 있는지 확인하는 함수
	virtual bool HandleItemDropped(const UItemDragDrop* op) override; // 아이템을 퀵슬롯에 등록하는 함수

private:
	/* 캐시 변수 */
	UPROPERTY(EditAnywhere, Category = "QuickSlot")
	EQuickSlot slotType = EQuickSlot::EQS_None; // 퀵슬롯 종류


	/* 바인딩 위젯 */
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> countText; // 수량 텍스트

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> keyText; // 단축키 라벨

public:
	/* 변수 Getter 함수 */
	UFUNCTION(BlueprintPure, Category = "QuickSlot")
	FORCEINLINE EQuickSlot GetSlotType() const { return slotType; }
};