#pragma once

#include "CoreMinimal.h"
#include "UI/InventoryPopupWidget.h"
#include "ItemSplitPopupWidget.generated.h"

class UButton;
class UTextBlock;
class USlider;
class UBorder;

UCLASS()
class WINDLESS_API UItemSplitPopupWidget : public UInventoryPopupWidget
{
	GENERATED_BODY()

public:
	/* 초기화 함수 */
	void SetupPopup(int32 inTargetX = -1, int32 inTargetY = -1, bool bInRotated = false); // 팝업을 설정하는 함수

protected:
	virtual void NativeConstruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override; // 키 입력 시 실행되는 함수
	virtual UWidget* GetPopupPanel() const override; // 팝업 상자를 반환하는 함수


	/* UI 조작 */
	UFUNCTION()
	void HandleSliderChanged(float value); // 슬라이더 값 변경 시 실행되는 함수

	UFUNCTION()
	void HandleMinusClicked(); // 수량 감소 버튼 클릭 시 실행되는 함수

	UFUNCTION()
	void HandlePlusClicked(); // 수량 증가 버튼 클릭 시 실행되는 함수

	UFUNCTION()
	void HandleConfirmClicked(); // 확인 버튼 클릭 시 실행되는 함수

	void SetSplitAmount(int32 amount); // 나눌 수량을 설정하는 함수
	void RefreshAmountText(); // 현재 수량 표시를 갱신하는 함수


	/* 바인딩 위젯 */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBorder> popupBorder; // 팝업 상자

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USlider> amountSlider; // 수량 선택 슬라이더

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> amountText; // 수량 표시 문구

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> confirmButton; // 확인 버튼

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> cancelButton; // 취소 버튼

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> minusButton; // 수량 감소 버튼

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> plusButton; // 수량 증가 버튼

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> headerText; // 아이템 이름 헤더

private:
	/* 나누기 배치 설정 */
	int32 targetX = -1; // 배치할 그리드 X
	int32 targetY = -1; // 배치할 그리드 Y
	int32 splitAmount = 1; // 나눌 수량
	int32 maxSplitAmount = 1; // 나눌 수 있는 최대 수량
	bool bTargetRotated = false; // 배치 시 회전 상태
};