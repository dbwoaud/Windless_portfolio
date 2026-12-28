#pragma once

#include "CoreMinimal.h"
#include "Components/FastTravelComponent.h"
#include "UI/SavePoint/MapMarkerTypes.h"
#include "UI/ViewModel/WindlessViewModel.h"
#include "FastTravelViewModel.generated.h"

/* 빠른 이동 화면 필드 */
enum class EFastTravelField : uint8
{
	Markers, // 지도 마커 목록
	Selection, // 선택된 목적지
	Travel, // 이동 가능 여부와 차단 사유
	Count
};

UCLASS()
class WINDLESS_API UFastTravelViewModel : public UWindlessViewModel
{
	GENERATED_BODY()

public:
	/* 필드 설정 */
	void SetMarkers(const TArray<FMapMarkerView>& newMarkers); // 마커 목록을 설정하는 함수
	void SelectDestination(FName savePointId); // 목적지를 선택하는 함수
	void SetBlockReason(EFastTravelBlockReason newReason); // 차단 사유를 설정하는 함수


	/* 표시용 변환 */
	FText GetDestinationName() const; // 선택된 목적지 이름을 반환하는 함수
	FText GetBlockReasonText() const; // 차단 사유 텍스트를 반환하는 함수

protected:
	virtual uint8 GetFieldCount() const override { return static_cast<uint8>(EFastTravelField::Count); }

private:
	/* 캐시 변수 */
	TArray<FMapMarkerView> markers; // 지도 마커 목록
	FName selectedId = NAME_None; // 선택된 목적지
	EFastTravelBlockReason blockReason = EFastTravelBlockReason::EFTB_NotActive; // 차단 사유


	/* 조회 */
	const FMapMarkerView* FindSelectedMarker() const; // 선택된 목적지의 마커를 찾는 함수


	/* 콜백 함수 */
	void NotifyField(EFastTravelField field) const; // 필드 변경을 알리는 함수

public:
	/* 변수의 Getter 함수 */
	FORCEINLINE const TArray<FMapMarkerView>& GetMarkers() const { return markers; }
	FORCEINLINE FName GetSelectedId() const { return selectedId; }
	FORCEINLINE bool CanTravel() const { return blockReason == EFastTravelBlockReason::EFTB_None; }
};