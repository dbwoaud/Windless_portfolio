#include "UI/SavePoint/FastTravelWidget.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/FastTravelComponent.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Level/Landmarks/LandmarkSubsystem.h"
#include "Level/SavePointSubsystem.h"
#include "Level/SoulMarkerSubsystem.h"
#include "UI/SavePoint/MapMarkerWidget.h"
#include "UI/ViewModel/FastTravelViewModel.h"

void UFastTravelWidget::SelectDestination(FName savePointId)
{
	if (!travelViewModel)
		return;

	travelViewModel->SelectDestination(savePointId);
	UpdateBlockReason();
}

void UFastTravelWidget::RefreshDisplay()
{
	if (!travelViewModel)
		return;

	travelViewModel->SetMarkers(CollectMarkers());
	UpdateBlockReason();
}

void UFastTravelWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	travelViewModel = NewObject<UFastTravelViewModel>(this);
	travelViewModel->onFieldChanged.AddUObject(this, &UFastTravelWidget::HandleTravelFieldChanged);

	if (travelButton)
		travelButton->OnClicked.AddDynamic(this, &UFastTravelWidget::HandleTravelClicked);
}

void UFastTravelWidget::NativeConstruct()
{
	Super::NativeConstruct();

	RefreshDisplay();
}

void UFastTravelWidget::HandleTravelFieldChanged(uint8 field)
{
	switch (static_cast<EFastTravelField>(field))
	{
	case EFastTravelField::Markers:
		RebuildMarkers();
		break;

	case EFastTravelField::Selection:
		RefreshSelection();
		break;

	case EFastTravelField::Travel:
		RefreshTravel();
		break;

	default:
		break;
	}
}

UFastTravelComponent* UFastTravelWidget::GetFastTravel() const
{
	APawn* pawn = GetOwningPlayerPawn();
	return pawn ? pawn->FindComponentByClass<UFastTravelComponent>() : nullptr;
}

TArray<FMapMarkerView> UFastTravelWidget::CollectMarkers() const
{
	TArray<FMapMarkerView> result;

	const UWorld* world = GetWorld();
	if (!world)
		return result;

	// 발견한 랜드마크
	if (const ULandmarkSubsystem* landmarks = world->GetSubsystem<ULandmarkSubsystem>())
	{
		for (const FLandmarkRecord& record : landmarks->GetDiscoveredLandmarks())
			result.Add({ record.landmarkId, record.displayName, record.location, EMapMarkerType::EMMT_Landmark });
	}

	// 손실 회수 지점
	const USoulMarkerSubsystem* soulMarkers = world->GetSubsystem<USoulMarkerSubsystem>();
	if (soulMarkers && soulMarkers->HasMarker())
	{
		const FSoulMarkerRecord record = soulMarkers->GetRecord();
		result.Add({ FName(TEXT("SoulLoss")), FText::FromString(FString::Printf(TEXT("탈피석 %d"), record.moltStones)),
			record.location, EMapMarkerType::EMMT_SoulLoss });
	}

	// 활성 세이브포인트
	if (const USavePointSubsystem* savePoints = world->GetSubsystem<USavePointSubsystem>())
	{
		for (const FSavePointRecord& record : savePoints->GetActivatedSavePoints())
			result.Add({ record.savePointId, record.displayName, record.respawnLocation, EMapMarkerType::EMMT_SavePoint });
	}

	return result;
}

void UFastTravelWidget::RebuildMarkers()
{
	if (markerCanvas)
		markerCanvas->ClearChildren();

	markers.Reset();

	if (!markerCanvas || !markerClass || !travelViewModel)
		return;

	const FMapProjection projection{ worldOrigin, worldSize, mapSize };
	for (const FMapMarkerView& view : travelViewModel->GetMarkers())
	{
		UMapMarkerWidget* marker = CreateWidget<UMapMarkerWidget>(GetOwningPlayer(), markerClass);
		if (!marker)
			continue;

		marker->Setup(view.markerId, view.label, view.type, this);

		if (UCanvasPanelSlot* canvasSlot = markerCanvas->AddChildToCanvas(marker))
		{
			canvasSlot->SetAnchors(FAnchors(0.f, 0.f));
			canvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));
			canvasSlot->SetAutoSize(true);
			canvasSlot->SetPosition(projection.ToMap(view.worldLocation));
			canvasSlot->SetZOrder(view.type == EMapMarkerType::EMMT_SavePoint ? 2 : 1);
		}

		markers.Add(marker);
	}
}

void UFastTravelWidget::RefreshSelection()
{
	if (!travelViewModel)
		return;

	for (UMapMarkerWidget* marker : markers)
	{
		if (marker)
			marker->SetSelected(marker->GetMarkerId() == travelViewModel->GetSelectedId());
	}

	if (destinationText)
		destinationText->SetText(travelViewModel->GetDestinationName());
}

void UFastTravelWidget::RefreshTravel()
{
	if (!travelViewModel)
		return;

	if (travelButton)
		travelButton->SetIsEnabled(travelViewModel->CanTravel());

	if (blockReasonText)
		blockReasonText->SetText(travelViewModel->GetBlockReasonText());
}

void UFastTravelWidget::UpdateBlockReason()
{
	if (!travelViewModel)
		return;

	const UFastTravelComponent* fastTravel = GetFastTravel();
	travelViewModel->SetBlockReason(fastTravel ? fastTravel->GetBlockReason(travelViewModel->GetSelectedId()) : EFastTravelBlockReason::EFTB_NotAtPoint);
}

void UFastTravelWidget::HandleTravelClicked()
{
	UFastTravelComponent* fastTravel = GetFastTravel();
	if (!fastTravel || !travelViewModel)
		return;

	if (fastTravel->TravelTo(travelViewModel->GetSelectedId()))
		OnTravelStartedBP();

	UpdateBlockReason();
}
