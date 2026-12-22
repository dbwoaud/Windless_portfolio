#include "UI/QuickSlot/BodyPartSectorWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"

void UBodyPartSectorWidget::SetSelectable(bool bInSelectable)
{
	bSelectable = bInSelectable;
	RefreshColor();
}

void UBodyPartSectorWidget::SetHighlighted(bool bInHighlighted)
{
	bHighlighted = bInHighlighted;
	RefreshColor();
}

void UBodyPartSectorWidget::SetPartStatus(float percent, const FText& healthText, bool bInjured)
{
	if (partHealthBar)
		partHealthBar->SetPercent(percent);

	if (partHealthText)
		partHealthText->SetText(healthText);

	if (injuryIcon)
		injuryIcon->SetVisibility(bInjured ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}

void UBodyPartSectorWidget::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshColor();
}

void UBodyPartSectorWidget::RefreshColor()
{
	if (!sectorImage)
		return;

	if (bHighlighted)
		sectorImage->SetColorAndOpacity(bSelectable ? highlightColor : invalidColor);
	else
		sectorImage->SetColorAndOpacity(bSelectable ? normalColor : disabledColor);
}