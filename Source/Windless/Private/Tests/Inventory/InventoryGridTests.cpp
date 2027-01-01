#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Items/InventoryGrid.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryGridBoundsTest, "Windless.Inventory.Grid.Bounds",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FInventoryGridBoundsTest::RunTest(const FString& Parameters)
{
	FInventoryGrid grid;
	grid.Init(4, 3);

	TestEqual(TEXT("전체 칸 수"), grid.Num(), 12);
	TestEqual(TEXT("초기 빈칸 수"), grid.CountFree(), 12);
	TestTrue(TEXT("오른쪽 아래 모서리는 범위 안"), grid.IsInside(3, 2));
	TestFalse(TEXT("가로 초과는 범위 밖"), grid.IsInside(4, 0));
	TestFalse(TEXT("음수 좌표는 범위 밖"), grid.IsInside(-1, 0));
	TestTrue(TEXT("범위 밖 칸은 점유로 취급"), grid.IsOccupied(4, 0));

	TestTrue(TEXT("그리드 전체 크기 배치 가능"), grid.CanPlace(0, 0, 4, 3));
	TestFalse(TEXT("가로 초과 배치 불가"), grid.CanPlace(1, 0, 4, 1));
	TestFalse(TEXT("세로 초과 배치 불가"), grid.CanPlace(0, 2, 1, 2));
	TestFalse(TEXT("음수 시작 배치 불가"), grid.CanPlace(-1, 0, 1, 1));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryGridFillClearTest, "Windless.Inventory.Grid.FillClear",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FInventoryGridFillClearTest::RunTest(const FString& Parameters)
{
	FInventoryGrid grid;
	grid.Init(4, 4);

	grid.Fill(1, 1, 2, 2);
	TestEqual(TEXT("2x2 점유 후 빈칸 수"), grid.CountFree(), 12);
	TestTrue(TEXT("점유 영역 내부"), grid.IsOccupied(2, 2));
	TestFalse(TEXT("점유 영역 바깥"), grid.IsOccupied(0, 0));
	TestFalse(TEXT("겹치는 영역 배치 불가"), grid.CanPlace(0, 0, 2, 2));
	TestTrue(TEXT("겹치지 않는 세로줄 배치 가능"), grid.CanPlace(3, 0, 1, 4));

	grid.Clear(1, 1, 1, 2);
	TestEqual(TEXT("왼쪽 열 해제 후 빈칸 수"), grid.CountFree(), 14);
	TestFalse(TEXT("해제된 칸"), grid.IsOccupied(1, 2));
	TestTrue(TEXT("해제하지 않은 칸 유지"), grid.IsOccupied(2, 1));

	grid.Init(3, 3);
	grid.Fill(2, 0, 2, 1);
	TestEqual(TEXT("범위 안쪽 1칸만 점유"), grid.CountFree(), 8);
	TestFalse(TEXT("다음 줄 첫 칸이 오염되지 않음"), grid.IsOccupied(0, 1));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryGridAutoPlaceTest, "Windless.Inventory.Grid.AutoPlace",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FInventoryGridAutoPlaceTest::RunTest(const FString& Parameters)
{
	FInventoryGrid grid;
	int32 x = -1, y = -1;
	bool bRotated = true;

	grid.Init(3, 3);
	TestTrue(TEXT("빈 그리드 배치 성공"), grid.FindAutoPlacement(1, 2, true, x, y, bRotated));
	TestEqual(TEXT("빈 그리드 X"), x, 0);
	TestEqual(TEXT("빈 그리드 Y"), y, 0);
	TestFalse(TEXT("빈 그리드는 회전하지 않음"), bRotated);

	grid.Init(4, 3);
	grid.Fill(0, 0, 2, 2);
	TestTrue(TEXT("두 번째 2x2 탐색 성공"), grid.FindFirstFit(2, 2, x, y));
	TestEqual(TEXT("같은 줄 오른쪽 X"), x, 2);
	TestEqual(TEXT("같은 줄 Y"), y, 0);

	grid.Fill(2, 0, 2, 2);
	TestFalse(TEXT("남은 4x1 공간에 2x2 불가"), grid.FindFirstFit(2, 2, x, y));
	TestTrue(TEXT("1x4는 회전하면 배치 가능"), grid.FindAutoPlacement(1, 4, true, x, y, bRotated));
	TestTrue(TEXT("회전 배치 플래그"), bRotated);
	TestEqual(TEXT("회전 배치 X"), x, 0);
	TestEqual(TEXT("회전 배치 Y"), y, 2);
	TestFalse(TEXT("회전 비허용 시 실패"), grid.FindAutoPlacement(1, 4, false, x, y, bRotated));
	TestFalse(TEXT("정사각형은 회전 시도 없이 실패"), grid.FindAutoPlacement(2, 2, true, x, y, bRotated));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryGridIgnoreTest, "Windless.Inventory.Grid.IgnoreSelf",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FInventoryGridIgnoreTest::RunTest(const FString& Parameters)
{
	FInventoryGrid grid;
	grid.Init(4, 1);
	grid.Fill(0, 0, 2, 1);

	TestFalse(TEXT("자기 자신과 겹치면 일반 판정은 불가"), grid.CanPlace(1, 0, 2, 1));
	TestTrue(TEXT("자기 영역을 무시하면 한 칸 이동 가능"), grid.CanPlaceIgnoring(1, 0, 2, 1, 0, 0, 2, 1));

	grid.Fill(3, 0, 1, 1);
	TestFalse(TEXT("다른 아이템과 겹치면 불가"), grid.CanPlaceIgnoring(2, 0, 2, 1, 0, 0, 2, 1));
	TestFalse(TEXT("범위를 벗어나면 불가"), grid.CanPlaceIgnoring(3, 0, 2, 1, 0, 0, 2, 1));
	TestEqual(TEXT("무시 영역 없음은 일반 판정과 동일"),
		grid.CanPlaceIgnoring(1, 0, 2, 1, 0, 0, 0, 0), grid.CanPlace(1, 0, 2, 1));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryGridPlacementsTest, "Windless.Inventory.Grid.Placements",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FInventoryGridPlacementsTest::RunTest(const FString& Parameters)
{
	/* 가운데 열이 막힌 3x3 */
	FInventoryGrid grid;
	grid.Init(3, 3);
	grid.Fill(1, 0, 1, 3);

	TestEqual(TEXT("1x1은 6개"), grid.CountPlacements(1, 1, true), 6);
	TestEqual(TEXT("빈칸이 6개여도 2x2는 0개"), grid.CountPlacements(2, 2, true), 0);
	TestEqual(TEXT("3x1은 회전 없이 0개"), grid.CountPlacements(3, 1, false), 0);
	TestEqual(TEXT("3x1은 회전하면 2개"), grid.CountPlacements(3, 1, true), 2);
	TestEqual(TEXT("크기 0은 0개"), grid.CountPlacements(0, 1, true), 0);
	TestEqual(TEXT("원본은 바뀌지 않음"), grid.CountFree(), 6);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryGridBackupTest, "Windless.Inventory.Grid.Backup",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FInventoryGridBackupTest::RunTest(const FString& Parameters)
{
	FInventoryGrid grid;
	grid.Init(3, 3);
	grid.Fill(0, 0, 2, 1);

	const FInventoryGrid backup = grid;
	grid.Clear(0, 0, 2, 1);
	grid.Fill(2, 2, 1, 1);
	TestTrue(TEXT("복사본은 원본 변경에 영향받지 않음"), backup.IsOccupied(0, 0));

	grid = backup;
	TestTrue(TEXT("복원 후 점유 칸 복구"), grid.IsOccupied(0, 0) && grid.IsOccupied(1, 0));
	TestFalse(TEXT("복원 후 나중에 채운 칸은 비어 있음"), grid.IsOccupied(2, 2));
	TestEqual(TEXT("빈칸 수 복구"), grid.CountFree(), 7);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS