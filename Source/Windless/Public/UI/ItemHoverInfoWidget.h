#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ItemHoverInfoWidget.generated.h"

class UBorder;
class UCanvasPanel;
class UTextBlock;
class UInventoryComponent;

UCLASS()
class WINDLESS_API UItemHoverInfoWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/* 초기화 함수 */
	bool SetupInfo(const UInventoryComponent* inventory, int64 uid); // 아이템 정보를 설정하는 함수
	void SetDocked(bool bInDocked) { bDocked = bInDocked; } // 가방 화면의 설명 칸에 붙일지 설정하는 함수

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


	/* 배치 */
	void UpdatePosition(); // 커서 위치를 기준으로 팝업을 배치하는 함수
	bool bDocked = false; // 가방 화면의 설명 칸에 붙어 있는지 여부


	/* 바인딩 위젯 */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> rootCanvas; // 팝업 루트 캔버스

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBorder> popupBorder; // 팝업 상자

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> itemNameText; // 아이템 이름

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> categoryText; // 카테고리/등급 문구

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> statText; // 스테이터스 문구


	/* 설정값 */
	UPROPERTY(EditAnywhere, Category = "HoverInfo")
	FVector2D cursorOffset = FVector2D(20.f, 20.f); // 커서로부터의 표시 간격

	UPROPERTY(EditAnywhere, Category = "HoverInfo")
	FVector2D screenEdgePadding = FVector2D(8.f, 8.f); // 화면 가장자리 여백

	UPROPERTY(EditAnywhere, Category = "HoverInfo")
	bool bFollowCursor = true; // 커서를 따라다닐지 여부
};