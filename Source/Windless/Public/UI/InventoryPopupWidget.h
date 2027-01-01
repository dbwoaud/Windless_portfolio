#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryPopupWidget.generated.h"

class UInventoryComponent;
class UInventoryWidget;
struct FItemData;

UCLASS(Abstract)
class WINDLESS_API UInventoryPopupWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/* 대상 아이템 */
	void SetTarget(UInventoryWidget* ownerWidget, UInventoryComponent* inventory, int64 uid); // 팝업의 대상 아이템을 설정하는 함수
	bool HasValidTarget() const; // 대상 아이템이 유효한지 확인하는 함수


	/* 닫기 */
	UFUNCTION()
	void ClosePopup(); // 팝업을 닫는 함수

protected:
	virtual void NativeConstruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override; // 키 입력 시 실행되는 함수
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override; // 마우스 클릭 시 실행되는 함수


	/* 캐시 변수 */
	UPROPERTY()
	TObjectPtr<UInventoryComponent> owningInventory = nullptr; // 소유 인벤토리

	UPROPERTY()
	TObjectPtr<UInventoryWidget> owningInventoryWidget = nullptr; // 소유 인벤토리 위젯

	int64 targetUID = 0; // 대상 아이템 인스턴스 UID


	/* 대상 아이템 */
	const FItemData* FindTargetData() const; // 대상 아이템의 원본 데이터를 반환하는 함수


	/* 팝업 */
	virtual UWidget* GetPopupPanel() const { return nullptr; } // 팝업 패널을 반환하는 함수

public:
	/* 변수 Getter 함수 */
	UFUNCTION(BlueprintPure, Category = "Inventory|Popup")
	FORCEINLINE int64 GetTargetUID() const { return targetUID; }
};