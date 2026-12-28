#pragma once

#include "CoreMinimal.h"
#include "MapMarkerTypes.generated.h"

/* 지도 마커 종류 */
UENUM(BlueprintType)
enum class EMapMarkerType : uint8
{
	EMMT_SavePoint UMETA(DisplayName = "SavePoint"),
	EMMT_Landmark  UMETA(DisplayName = "Landmark"),
	EMMT_SoulLoss  UMETA(DisplayName = "SoulLoss")
};

/* 지도에 표시할 마커 */
struct FMapMarkerView
{
	FName markerId = NAME_None; // 마커 ID
	FText label; // 표시 이름
	FVector worldLocation = FVector::ZeroVector; // 월드 위치
	EMapMarkerType type = EMapMarkerType::EMMT_SavePoint; // 마커 종류
};

/* 월드 좌표 -> 지도 좌표 변환 */
struct FMapProjection
{
	FVector2D worldOrigin = FVector2D::ZeroVector; // 지도 좌상단의 월드 좌표
	FVector2D worldSize = FVector2D::ZeroVector; // 지도가 덮는 월드 범위
	FVector2D mapSize = FVector2D::ZeroVector; // 지도 이미지 크기

	FVector2D ToMap(const FVector& worldLocation) const // 월드 좌표를 지도 픽셀 좌표로 변환하는 함수
	{
		const double ratioX = (worldSize.X != 0.0) ? (worldLocation.X - worldOrigin.X) / worldSize.X : 0.0;
		const double ratioY = (worldSize.Y != 0.0) ? (worldLocation.Y - worldOrigin.Y) / worldSize.Y : 0.0;

		return FVector2D(FMath::Clamp(ratioX, 0.0, 1.0) * mapSize.X, FMath::Clamp(ratioY, 0.0, 1.0) * mapSize.Y);
	}
};