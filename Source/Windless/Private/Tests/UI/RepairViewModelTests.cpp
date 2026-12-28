#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/ViewModel/RepairViewModel.h"

namespace
{
	FRepairToolEntry MakeRepairTool(int64 uid, float charge)
	{
		FRepairToolEntry entry;
		entry.instanceUID = uid;
		entry.toolName = FText::FromString(TEXT("수리도구"));
		entry.currentCharge = charge;
		entry.maxCharge = 100.f;
		return entry;
	}

	FRepairTargetEntry MakeRepairTarget(int64 uid, float durability)
	{
		FRepairTargetEntry entry;
		entry.instanceUID = uid;
		entry.currentDurability = durability;
		entry.maxDurability = 60.f;
		entry.requiredCharge = 60.f - durability;
		return entry;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRepairViewSelectionTest, "Windless.UI.Repair.Selection",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FRepairViewSelectionTest::RunTest(const FString& Parameters)
{
	URepairViewModel* viewModel = NewObject<URepairViewModel>();

	/* 첫 번째 도구 선택 및 갱신 */
	viewModel->SetEntries({ MakeRepairTool(1, 100.f), MakeRepairTool(2, 50.f) }, {});
	TestTrue(TEXT("첫 번째 도구"), viewModel->GetSelectedToolUID() == 1);
	viewModel->SelectTool(2);
	viewModel->SetEntries({ MakeRepairTool(1, 100.f), MakeRepairTool(2, 20.f) }, {});
	TestTrue(TEXT("선택 유지"), viewModel->GetSelectedToolUID() == 2);

	/* 같은 도구 재선택 */
	int32 notifyCount = 0;
	viewModel->onFieldChanged.AddLambda([&notifyCount](uint8) { ++notifyCount; });
	viewModel->SelectTool(2);
	TestEqual(TEXT("알림 없음"), notifyCount, 0);

	/* 도구 소진 */
	viewModel->SetEntries({ MakeRepairTool(1, 100.f) }, {});
	TestTrue(TEXT("남은 도구로 이동"), viewModel->GetSelectedToolUID() == 1);
	viewModel->SetEntries({}, {});
	TestTrue(TEXT("선택 없음"), viewModel->GetSelectedTool() == nullptr);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRepairViewCanRepairTest, "Windless.UI.Repair.CanRepair",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FRepairViewCanRepairTest::RunTest(const FString& Parameters)
{
	URepairViewModel* viewModel = NewObject<URepairViewModel>();
	const TArray<FRepairTargetEntry> targets = { MakeRepairTarget(10, 30.f), MakeRepairTarget(11, 60.f) };

	viewModel->SetEntries({ MakeRepairTool(1, 5.f) }, targets);
	TestTrue(TEXT("충전량이 모자라도 부분 수리 가능"), viewModel->CanRepair(10));
	TestFalse(TEXT("최대 내구도는 불가"), viewModel->CanRepair(11));
	TestFalse(TEXT("없는 장비는 불가"), viewModel->CanRepair(99));

	viewModel->SetEntries({ MakeRepairTool(1, 0.f) }, targets);
	TestFalse(TEXT("충전량 0은 불가"), viewModel->CanRepair(10));

	viewModel->SetEntries({}, targets);
	TestFalse(TEXT("도구가 없으면 불가"), viewModel->CanRepair(10));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRepairViewFormatTest, "Windless.UI.Repair.Format",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FRepairViewFormatTest::RunTest(const FString& Parameters)
{
	URepairViewModel* viewModel = NewObject<URepairViewModel>();
	TestTrue(TEXT("도구가 없으면 빈 문구"), viewModel->GetSelectedToolText().IsEmpty());

	viewModel->SetEntries({ MakeRepairTool(1, 65.f) }, {});
	TestEqual(TEXT("도구 요약"), viewModel->GetSelectedToolText().ToString(), FString(TEXT("수리도구   65 / 100")));

	TestEqual(TEXT("내구도 비율"), MakeRepairTarget(10, 30.f).GetDurabilityPercent(), 0.5f);
	TestEqual(TEXT("최대 내구도 0이면 0"), FRepairTargetEntry().GetDurabilityPercent(), 0.f);
	return true;
}

#endif