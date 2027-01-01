#pragma once

#include "CoreMinimal.h"
#include "UI/InventorySlotWidget.h"
#include "EquipmentSlotWidget.generated.h"

class UProgressBar;

UCLASS()
class WINDLESS_API UEquipmentSlotWidget : public UInventorySlotWidget
{
	GENERATED_BODY()

public:
	/* 초기화 함수 */
	virtual void InitializeSlot(UInventoryComponent* inventory, UInventoryWidget* ownerWidget) override; // 인벤토리와 슬롯을 초기화하는 함수

protected:
	/* 슬롯 내용 */
	virtual int64 GetItemUID() const override; // 장착된 아이템의 UID를 반환하는 함수
	virtual EEquipSlot GetEquipSlot() const override; // 장비 슬롯을 반환하는 함수
	virtual void ApplyItem(const WindlessItemSlot::FItemSlotView& view) override; // 등급 테두리와 내구도를 적용하는 함수


	/* 드래그 앤 드롭 */
	virtual void SetupDrag(UItemDragDrop* op) override; // 장비 슬롯의 드래그 정보를 설정하는 함수
	virtual bool CanAcceptItem(const UItemDragDrop* op) const override; // 장착하거나 사용할 수 있는지 확인하는 함수
	virtual bool HandleItemDropped(const UItemDragDrop* op) override; // 아이템을 장착하거나 사용하는 함수

private:
	/* 부위 사용 */
	bool UseItemOnPart(int64 instanceUID, EBodyPart part) const; // 부위에 아이템 사용을 요청하는 함수


	/* 캐시 변수 */
	UPROPERTY(EditAnywhere, Category = "Equip")
	EEquipSlot slotType = EEquipSlot::EES_None; // 장비 슬롯 장착 부위


	/* 바인딩 위젯 */
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> gradeBorder; // 등급 색 테두리

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> durabilityBar; // 내구도 바

public:
	/* 변수 Getter 함수 */
	UFUNCTION(BlueprintPure, Category = "Equip")
	FORCEINLINE EEquipSlot GetSlotType() const { return slotType; }
};