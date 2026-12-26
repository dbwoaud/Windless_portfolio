#pragma once

#include "CoreMinimal.h"
#include "UI/ViewModel/WindlessViewModel.h"
#include "Items/QuickSlotTypes.h"
#include "InventoryViewModel.generated.h"

class UInventoryComponent;

DECLARE_DELEGATE(FOnInventoryPendingAdded);

/* 가방 창 영역 */
enum class EInventoryField : uint8
{
	PlayerItems, // 가방 그리드
	StorageItems, // 창고 그리드
	Equipment, // 장비 칸
	QuickSlots, // 소모품 칸
	Storage, // 창고
	Count
};

UCLASS()
class WINDLESS_API UInventoryViewModel : public UWindlessViewModel
{
	GENERATED_BODY()

public:
	/* 인벤토리 연결 */
	void SetPlayerInventory(UInventoryComponent* inventory); // 플레이어 인벤토리를 연결하는 함수
	void SetStorageInventory(UInventoryComponent* inventory); // 창고 인벤토리를 연결하는 함수
	void Disconnect(); // 모든 인벤토리 연결을 해제하는 함수


	/* 변경 모으기 */
	bool HasPendingFields() const { return pendingMask != 0; } // 인벤토리 영역 변경이 있는지 확인하는 함수
	void FlushPendingFields(); // 인벤토리 영역 변경을 알리는 함수


	/* 조회 */
	UInventoryComponent* GetTransferTarget(const UInventoryComponent* source) const; // 빠른 보관으로 옮길 반대쪽 인벤토리를 반환하는 함수


	/* 델리게이트 */
	FOnInventoryPendingAdded onPendingAdded; // 인벤토리 영역 변경이 처음 생길 시 실행되는 델리게이트

protected:
	virtual uint8 GetFieldCount() const override { return static_cast<uint8>(EInventoryField::Count); }

private:
	/* 캐시 변수 */
	UPROPERTY()
	TObjectPtr<UInventoryComponent> playerInventory = nullptr; // 플레이어 인벤토리

	UPROPERTY()
	TObjectPtr<UInventoryComponent> storageInventory = nullptr; // 창고 인벤토리

	uint8 pendingMask = 0; // 아직 알리지 않은 인벤토리 영역


	/* 구독 */
	void UnbindPlayer(); // 플레이어 인벤토리 구독을 해제하는 함수
	void UnbindStorage(); // 창고 인벤토리 구독을 해제하는 함수
	void MarkPending(EInventoryField field); // 영역 변경을 표시하는 함수


	/* 콜백 함수 */
	UFUNCTION()
	void HandlePlayerInventoryChanged(); // 플레이어 인벤토리 변경을 처리하는 함수

	UFUNCTION()
	void HandlePlayerEquipmentChanged(); // 장착 상태 변경을 처리하는 함수

	UFUNCTION()
	void HandlePlayerQuickSlotChanged(EQuickSlot quickSlot); // 퀵슬롯 변경을 처리하는 함수

	UFUNCTION()
	void HandleStorageInventoryChanged(); // 창고 인벤토리 변경을 처리하는 함수

public:
	/* 변수의 Getter 함수 */
	FORCEINLINE UInventoryComponent* GetPlayerInventory() const { return playerInventory; }
	FORCEINLINE UInventoryComponent* GetStorageInventory() const { return storageInventory; }
};