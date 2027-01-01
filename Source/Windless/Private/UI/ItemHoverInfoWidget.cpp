#include "UI/ItemHoverInfoWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Brushes/SlateNoResource.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/TextBlock.h"
#include "UI/ItemInfoText.h"
#include "UI/PopupPlacement.h"
#include "UI/WindlessUIStyle.h"

bool UItemHoverInfoWidget::SetupInfo(const UInventoryComponent* inventory, int64 uid)
{
	WindlessItemInfo::FItemInfoView view;
	if (!WindlessItemInfo::ReadView(inventory, uid, view))
		return false;

	WindlessItemInfo::ApplyTexts(itemNameText, categoryText, statText, view);
	UpdatePosition();
	return true;
}

void UItemHoverInfoWidget::NativeConstruct()
{
	Super::NativeConstruct();

	WindlessUI::StyleTree(this);
	SetVisibility(ESlateVisibility::HitTestInvisible);
	SetIsFocusable(false);
	UpdatePosition();
}

void UItemHoverInfoWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (bFollowCursor)
		UpdatePosition();
}

void UItemHoverInfoWidget::UpdatePosition()
{
	if (!popupBorder)
		return;

	if (bDocked)
	{
		popupBorder->SetBrush(FSlateNoResource());
		popupBorder->SetPadding(FMargin(0.f));
		WindlessPopup::PlaceOnCanvas(popupBorder, FVector2D::ZeroVector);
		return;
	}

	const FVector2D mousePos = UWidgetLayoutLibrary::GetMousePositionOnViewport(this);
	WindlessPopup::PlaceInViewport(popupBorder, mousePos + cursorOffset, screenEdgePadding);
}