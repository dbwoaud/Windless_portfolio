#include "UI/ViewModel/FastTravelViewModel.h"

void UFastTravelViewModel::SetMarkers(const TArray<FMapMarkerView>& newMarkers)
{
	markers = newMarkers;

	if (!FindSelectedMarker())
		selectedId = NAME_None;

	NotifyField(EFastTravelField::Markers);
	NotifyField(EFastTravelField::Selection);
}

void UFastTravelViewModel::SelectDestination(FName savePointId)
{
	SetField(selectedId, savePointId, EFastTravelField::Selection);
}

void UFastTravelViewModel::SetBlockReason(EFastTravelBlockReason newReason)
{
	blockReason = newReason;
	NotifyField(EFastTravelField::Travel);
}

FText UFastTravelViewModel::GetDestinationName() const
{
	const FMapMarkerView* marker = FindSelectedMarker();
	return marker ? marker->label : FText::GetEmpty();
}

FText UFastTravelViewModel::GetBlockReasonText() const
{
	switch (blockReason)
	{
	case EFastTravelBlockReason::EFTB_InCombat:   return FText::FromString(TEXT("전투 중에는 이동할 수 없습니다"));
	case EFastTravelBlockReason::EFTB_SamePoint:  return FText::FromString(TEXT("이미 이 세이브포인트에 있습니다"));
	case EFastTravelBlockReason::EFTB_NotActive:  return FText::FromString(TEXT("목적지를 선택하세요"));
	case EFastTravelBlockReason::EFTB_NotAtPoint: return FText::FromString(TEXT("세이브포인트에서만 이동할 수 있습니다"));
	default:                                      return FText::GetEmpty();
	}
}

const FMapMarkerView* UFastTravelViewModel::FindSelectedMarker() const
{
	return markers.FindByPredicate([this](const FMapMarkerView& marker)
		{
			return marker.type == EMapMarkerType::EMMT_SavePoint && marker.markerId == selectedId;
		});
}

void UFastTravelViewModel::NotifyField(EFastTravelField field) const
{
	onFieldChanged.Broadcast(static_cast<uint8>(field));
}