#pragma once

#include "CoreMinimal.h"

class WINDLESS_API FInventoryGrid
{
public:
	/* 초기화 함수 */
	void Init(int32 inWidth, int32 inHeight); // 인벤토리 그리드를 초기화하는 함수


	/* 그리드 판정 확인 */
	bool IsInside(int32 x, int32 y) const; // 좌표가 그리드 범위 안인지 확인하는 함수
	bool IsOccupied(int32 x, int32 y) const; // 칸이 점유되었는지 확인하는 함수
	bool CanPlace(int32 x, int32 y, int32 w, int32 h) const; // 배치 가능 여부를 확인하는 함수
	bool CanPlaceIgnoring(int32 x, int32 y, int32 w, int32 h, int32 ignoreX, int32 ignoreY, int32 ignoreW, int32 ignoreH) const; // 자신의 영역을 제외하고 배치 가능 여부를 확인하는 함수


	/* 그리드 상태 변경 */
	void Fill(int32 x, int32 y, int32 w, int32 h); // 그리드 영역을 채우는 함수
	void Clear(int32 x, int32 y, int32 w, int32 h); // 그리드 영역을 비우는 함수


	/* 그리드 탐색 */
	bool FindFirstFit(int32 w, int32 h, int32& outX, int32& outY) const; // Y축 우선, X축 차순으로 첫 빈 영역을 찾는 함수
	bool FindAutoPlacement(int32 w, int32 h, bool bAllowRotate, int32& outX, int32& outY, bool& bOutRotated) const; // 회전을 포함한 자동 배치 위치를 찾는 함수
	int32 CountFree() const; // 빈칸 개수를 반환하는 함수
	int32 CountPlacements(int32 w, int32 h, bool bAllowRotate) const; // 배치 가능 개수를 반환하는 함수

private:
	/* 그리드 상태 변경 */
	void SetRect(int32 x, int32 y, int32 w, int32 h, bool bOccupied); // 그리드 영역의 점유 상태를 설정하는 함수


	/* 그리드 설정 */
	int32 width = 0; // 인벤토리의 가로 크기
	int32 height = 0; // 인벤토리의 세로 크기
	TArray<bool> cells; // 인벤토리 칸의 점유 상태 배열


	/* 좌표 변환 */
	FORCEINLINE int32 ToIndex(int32 x, int32 y) const { return y * width + x; } // 2차원 좌표를 1차원 인덱스로 변환하는 함수

public:
	/* 변수 Getter 함수 */
	FORCEINLINE int32 GetWidth() const { return width; }
	FORCEINLINE int32 GetHeight() const { return height; }
	FORCEINLINE int32 Num() const { return cells.Num(); }
};