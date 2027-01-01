#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/PopupPlacement.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPopupPlacementClampTest, "Windless.UI.PopupPlacement.Clamp",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FPopupPlacementClampTest::RunTest(const FString& Parameters)
{
	const FVector2D popupSize(200.f, 300.f);
	const FVector2D viewportSize(1920.f, 1080.f);
	const FVector2D padding(8.f, 8.f);

	auto Clamp = [&](float x, float y)
		{
			return WindlessPopup::ClampToViewport(FVector2D(x, y), popupSize, viewportSize, padding);
		};

	TestEqual(TEXT("화면 안은 그대로"), Clamp(500.f, 400.f), FVector2D(500.f, 400.f));
	TestEqual(TEXT("오른쪽 아래는 안쪽으로 이동"), Clamp(1900.f, 1070.f), FVector2D(1712.f, 772.f));
	TestEqual(TEXT("왼쪽 위는 여백까지 이동"), Clamp(-50.f, 0.f), FVector2D(8.f, 8.f));
	TestEqual(TEXT("한 축만 넘으면 그 축만 이동"), Clamp(1900.f, 400.f), FVector2D(1712.f, 400.f));

	/* 화면보다 큰 팝업 */
	const FVector2D hugePopup(3000.f, 2000.f);
	TestEqual(TEXT("화면보다 크면 왼쪽 위에 맞춤"), WindlessPopup::ClampToViewport(FVector2D(500.f, 400.f), hugePopup, viewportSize, padding), padding);
	return true;
}

#endif