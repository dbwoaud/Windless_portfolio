#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Items/QuickSlotTypes.h"
#include "QuickSlotBarWidget.generated.h"

class UQuickSlotWidget;
class UQuickSlotViewModel;

UCLASS()
class WINDLESS_API UQuickSlotBarWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/* 뷰모델 */
	void BindQuickSlotViewModel(UQuickSlotViewModel* viewModel); // 퀵슬롯 뷰모델을 할당하는 함수

protected:
	virtual void NativeConstruct() override;
	

	/* 캐시 변수 */
	UPROPERTY()
	TObjectPtr<UQuickSlotViewModel> quickSlotViewModel = nullptr; // 퀵슬롯 뷰모델


	/* 바인딩 위젯 */
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UQuickSlotWidget> recoverySlot; // 회복 슬롯

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UQuickSlotWidget> consumeSlot1; // 소모품 슬롯 1

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UQuickSlotWidget> consumeSlot2; // 소모품 슬롯 2

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UQuickSlotWidget> consumeSlot3; // 소모품 슬롯 3

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UQuickSlotWidget> consumeSlot4; // 소모품 슬롯 4


	/* 뷰모델 */
	void HandleQuickSlotFieldChanged(uint8 field); // 퀵슬롯 필드 변경을 처리하는 함수


	/* 위젯 */
	UQuickSlotWidget* GetSlotWidget(EQuickSlot slot) const; // 슬롯 종류에 대응하는 위젯을 반환하는 함수

	
	/* 델리게이트 */
	FDelegateHandle quickSlotChangedHandle; // 퀵슬롯 필드 변경 시 실행되는 델리게이트
};