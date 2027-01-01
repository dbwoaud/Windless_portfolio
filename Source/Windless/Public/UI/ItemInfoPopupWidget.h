#pragma once

#include "CoreMinimal.h"
#include "UI/InventoryPopupWidget.h"
#include "UI/ItemInfoText.h"
#include "ItemInfoPopupWidget.generated.h"

class UBorder;
class UButton;
class UImage;
class UTextBlock;

UCLASS()
class WINDLESS_API UItemInfoPopupWidget : public UInventoryPopupWidget
{
	GENERATED_BODY()

public:
	/* 초기화 함수 */
	void SetupInfo(); // 대상 아이템 정보를 표시하는 함수

protected:
	virtual void NativeConstruct() override;
	virtual UWidget* GetPopupPanel() const override; // 팝업 상자를 반환하는 함수


	/* UI 갱신 */
	void ApplyDetails(const WindlessItemInfo::FItemInfoView& view); // 아이콘과 설명문을 위젯에 적용하는 함수


	/* 바인딩 위젯 */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBorder> popupBorder; // 팝업 상자

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> itemNameText; // 아이템 이름

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> categoryText; // 카테고리/등급 문구

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> statText; // 스테이터스 문구

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> iconImage; // 아이템 아이콘

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> iconFrame; // 아이콘 등급 테두리

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> descriptionText; // 설명문

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> closeButton; // 닫기 버튼
};