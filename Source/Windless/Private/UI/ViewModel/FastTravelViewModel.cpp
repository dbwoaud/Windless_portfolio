#include "UI/ViewModel/FastTravelViewModel.h"

#define LOCTEXT_NAMESPACE "FastTravelViewModel"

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
	case EFastTravelBlockReason::EFTB_InCombat:   return LOCTEXT("InCombat", "전투 중에는 이동할 수 없습니다");
	case EFastTravelBlockReason::EFTB_SamePoint:  return LOCTEXT("SamePoint", "이미 이 세이브포인트에 있습니다");
	case EFastTravelBlockReason::EFTB_NotActive:  return LOCTEXT("NotActive", "목적지를 선택하세요");
	case EFastTravelBlockReason::EFTB_NotAtPoint: return LOCTEXT("NotAtPoint", "세이브포인트에서만 이동할 수 있습니다");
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

#undef LOCTEXT_NAMESPACE