#include "UI/PopupPlacement.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Widget.h"

FVector2D WindlessPopup::ClampToViewport(const FVector2D& position, const FVector2D& popupSize, const FVector2D& viewportSize, const FVector2D& padding)
{
	const FVector2D maxPosition = viewportSize - popupSize - padding;
	return FVector2D(
		FMath::Clamp(position.X, padding.X, FMath::Max(padding.X, maxPosition.X)),
		FMath::Clamp(position.Y, padding.Y, FMath::Max(padding.Y, maxPosition.Y)));
}

void WindlessPopup::PlaceOnCanvas(UWidget* panel, const FVector2D& position)
{
	UCanvasPanelSlot* canvasSlot = panel ? Cast<UCanvasPanelSlot>(panel->Slot) : nullptr;
	if (!canvasSlot)
		return;

	canvasSlot->SetAutoSize(true);
	canvasSlot->SetAlignment(FVector2D::ZeroVector);
	canvasSlot->SetPosition(position);
}

void WindlessPopup::PlaceInViewport(UWidget* panel, const FVector2D& position, const FVector2D& padding)
{
	if (!panel)
		return;

	panel->ForceLayoutPrepass();
	const FVector2D popupSize = panel->GetDesiredSize();
	const FVector2D viewportSize = UWidgetLayoutLibrary::GetViewportWidgetGeometry(panel).GetLocalSize();
	PlaceOnCanvas(panel, ClampToViewport(position, popupSize, viewportSize, padding));
}