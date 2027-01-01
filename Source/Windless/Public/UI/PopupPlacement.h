#pragma once

#include "CoreMinimal.h"

class UWidget;

/* 팝업 배치 */
namespace WindlessPopup
{
	WINDLESS_API FVector2D ClampToViewport(const FVector2D& position, const FVector2D& popupSize, const FVector2D& viewportSize, const FVector2D& padding); // 팝업이 화면을 벗어나지 않는 좌표를 계산하는 함수
	WINDLESS_API void PlaceOnCanvas(UWidget* panel, const FVector2D& position); // 캔버스 위에 팝업 상자를 배치하는 함수
	WINDLESS_API void PlaceInViewport(UWidget* panel, const FVector2D& position, const FVector2D& padding); // 뷰포트에 팝업 상자를 배치하는 함수
}