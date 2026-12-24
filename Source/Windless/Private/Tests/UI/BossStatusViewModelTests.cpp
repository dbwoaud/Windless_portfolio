#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/ViewModel/BossStatusViewModel.h"
#include "Algo/Count.h"

namespace
{
	struct FBossFieldRecorder
	{
		TArray<uint8> fields;

		void Watch(UWindlessViewModel* viewModel)
		{
			viewModel->onFieldChanged.AddLambda([this](uint8 field) { fields.Add(field); });
		}

		int32 CountOf(EBossStatusField field) const
		{
			return Algo::Count(fields, static_cast<uint8>(field));
		}
	};
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBossStatusChangeOnlyTest, "Windless.UI.Boss.ChangeOnly",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FBossStatusChangeOnlyTest::RunTest(const FString& Parameters)
{
	UBossStatusViewModel* viewModel = NewObject<UBossStatusViewModel>();
	FBossFieldRecorder recorder;
	recorder.Watch(viewModel);

	TestFalse(TEXT("기본은 숨김"), viewModel->IsVisible());

	/* 전투 시작 */
	viewModel->SetBossName(FText::FromString(TEXT("두억시니")));
	viewModel->SetHealthPercent(1.f);
	viewModel->SetVisible(true);
	TestEqual(TEXT("이름 알림"), recorder.CountOf(EBossStatusField::Name), 1);
	TestEqual(TEXT("같은 체력은 무시"), recorder.CountOf(EBossStatusField::Health), 0);
	TestEqual(TEXT("표시 알림"), recorder.CountOf(EBossStatusField::Visible), 1);

	/* 피격 */
	recorder.fields.Reset();
	viewModel->SetBossName(FText::FromString(TEXT("두억시니")));
	viewModel->SetHealthPercent(0.6f);
	viewModel->SetVisible(true);
	TestEqual(TEXT("체력 알림"), recorder.CountOf(EBossStatusField::Health), 1);
	TestEqual(TEXT("다른 필드는 알리지 않음"), recorder.fields.Num(), 1);

	/* 저장값 */
	TestEqual(TEXT("이름"), viewModel->GetBossName().ToString(), FString(TEXT("두억시니")));
	TestEqual(TEXT("체력"), viewModel->GetHealthPercent(), 0.6f);

	/* 전체 반영 */
	recorder.fields.Reset();
	viewModel->BroadcastAll();
	TestEqual(TEXT("필드 개수만큼 알림"), recorder.fields.Num(), static_cast<int32>(EBossStatusField::Count));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBossStatusHealthClampTest, "Windless.UI.Boss.HealthClamp",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FBossStatusHealthClampTest::RunTest(const FString& Parameters)
{
	UBossStatusViewModel* viewModel = NewObject<UBossStatusViewModel>();

	viewModel->SetHealthPercent(-0.5f);
	TestEqual(TEXT("0보다 작아지지 않음"), viewModel->GetHealthPercent(), 0.f);

	viewModel->SetHealthPercent(1.5f);
	TestEqual(TEXT("1보다 커지지 않음"), viewModel->GetHealthPercent(), 1.f);
	return true;
}

#endif