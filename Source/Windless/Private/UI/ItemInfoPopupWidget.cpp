#include "UI/ItemInfoPopupWidget.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/InventoryComponent.h"
#include "Components/TextBlock.h"

void UItemInfoPopupWidget::SetupInfo()
{
	WindlessItemInfo::FItemInfoView view;
	if (!WindlessItemInfo::ReadView(owningInventory, targetUID, view))
	{
		ClosePopup();
		return;
	}

	WindlessItemInfo::ApplyTexts(itemNameText, categoryText, statText, view);
	ApplyDetails(view);
}

void UItemInfoPopupWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (closeButton)
		closeButton->OnClicked.AddDynamic(this, &UItemInfoPopupWidget::ClosePopup);
}

UWidget* UItemInfoPopupWidget::GetPopupPanel() const
{
	return popupBorder;
}

void UItemInfoPopupWidget::ApplyDetails(const WindlessItemInfo::FItemInfoView& view)
{
	/* 아이템 아이콘 */
	if (iconImage)
	{
		if (view.icon)
			iconImage->SetBrushFromTexture(view.icon);

		iconImage->SetVisibility(view.icon ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}

	/* 아이콘 등급 테두리 */
	if (iconFrame)
	{
		iconFrame->SetColorAndOpacity(view.gradeColor);
		iconFrame->SetVisibility(view.icon ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}

	/* 설명문 */
	if (descriptionText)
	{
		descriptionText->SetText(view.description);
		descriptionText->SetVisibility(view.description.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}
}