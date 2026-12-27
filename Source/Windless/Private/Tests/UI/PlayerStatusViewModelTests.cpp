#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/ViewModel/PlayerStatusViewModel.h"
#include "Algo/Count.h"

namespace
{
	struct FStatusFieldRecorder
	{
		TArray<uint8> fields;

		void Watch(UWindlessViewModel* viewModel)
		{
			viewModel->onFieldChanged.AddLambda([this](uint8 field) { fields.Add(field); });
		}

		int32 CountOf(EPlayerStatusField field) const
		{
			return Algo::Count(fields, static_cast<uint8>(field));
		}
	};
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPlayerStatusChangeOnlyTest, "Windless.UI.Status.ChangeOnly",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FPlayerStatusChangeOnlyTest::RunTest(const FString& Parameters)
{
	UPlayerStatusViewModel* viewModel = NewObject<UPlayerStatusViewModel>();
	FStatusFieldRecorder recorder;
	recorder.Watch(viewModel);

	/* 기본값과 같은 값은 알리지 않음 */
	viewModel->SetStamina({ 1.f, 0.f, 1.f });
	viewModel->SetChaosState(EChaosState::ECS_Neutral);
	TestEqual(TEXT("같은 값이면 알림 없음"), recorder.fields.Num(), 0);

	/* 바뀐 값은 해당 필드만 한 번 알림 */
	viewModel->SetStamina({ 40.f, 0.f, 100.f });
	TestEqual(TEXT("스태미나 변경 알림 1회"), recorder.CountOf(EPlayerStatusField::Stamina), 1);
	TestEqual(TEXT("다른 필드는 알리지 않음"), recorder.fields.Num(), 1);

	/* 같은 값을 다시 넣으면 알리지 않음 */
	viewModel->SetStamina({ 40.f, 0.f, 100.f });
	TestEqual(TEXT("반복 설정은 무시"), recorder.CountOf(EPlayerStatusField::Stamina), 1);

	/* 정수, 열거형 필드 */
	viewModel->SetMoltStones(12);
	viewModel->SetChaosState(EChaosState::ECS_Collapse2);
	TestEqual(TEXT("탈피석 알림"), recorder.CountOf(EPlayerStatusField::MoltStones), 1);
	TestEqual(TEXT("혼돈 단계 알림"), recorder.CountOf(EPlayerStatusField::ChaosState), 1);

	/* 저장된 값 */
	TestEqual(TEXT("스태미나 값"), viewModel->GetStaminaPercent(), 0.4f);
	TestEqual(TEXT("탈피석 값"), viewModel->GetMoltStones(), 12);
	TestEqual(TEXT("혼돈 단계 값"), viewModel->GetChaosState(), EChaosState::ECS_Collapse2);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPlayerStatusBroadcastAllTest, "Windless.UI.Status.BroadcastAll",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FPlayerStatusBroadcastAllTest::RunTest(const FString& Parameters)
{
	UPlayerStatusViewModel* viewModel = NewObject<UPlayerStatusViewModel>();
	FStatusFieldRecorder recorder;
	recorder.Watch(viewModel);

	/* 구독 직후 모든 필드를 한 번씩 반영 */
	viewModel->BroadcastAll();
	TestEqual(TEXT("필드 개수만큼 알림"), recorder.fields.Num(), static_cast<int32>(EPlayerStatusField::Count));

	for (uint8 field = 0; field < static_cast<uint8>(EPlayerStatusField::Count); ++field)
		TestEqual(*FString::Printf(TEXT("필드 %d 한 번"), field), recorder.CountOf(static_cast<EPlayerStatusField>(field)), 1);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPlayerStatusFormatTest, "Windless.UI.Status.Format",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FPlayerStatusFormatTest::RunTest(const FString& Parameters)
{
	UPlayerStatusViewModel* viewModel = NewObject<UPlayerStatusViewModel>();

	/* 혼돈 단계 색 */
	TestTrue(TEXT("중립은 회색"), viewModel->GetChaosColor().Equals(FLinearColor(0.6f, 0.6f, 0.6f, 1.f)));

	viewModel->SetChaosState(EChaosState::ECS_Collapse3);
	TestTrue(TEXT("붕괴 3은 진홍"), viewModel->GetChaosColor().Equals(FLinearColor(0.7f, 0.f, 0.f, 1.f)));

	viewModel->SetChaosState(EChaosState::ECS_Awakening1);
	TestTrue(TEXT("각성 1은 하늘색"), viewModel->GetChaosColor().Equals(FLinearColor(0.2f, 0.6f, 0.9f, 1.f)));

	/* 탈피석 텍스트 */
	viewModel->SetMoltStones(12345);
	TestEqual(TEXT("탈피석 텍스트"), viewModel->GetMoltStonesText().ToString(), FString(TEXT("12345")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPlayerStatusHudVisibleTest, "Windless.UI.Status.HudVisible",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FPlayerStatusHudVisibleTest::RunTest(const FString& Parameters)
{
	UPlayerStatusViewModel* viewModel = NewObject<UPlayerStatusViewModel>();
	FStatusFieldRecorder recorder;
	recorder.Watch(viewModel);

	TestTrue(TEXT("기본은 보임"), viewModel->IsHudVisible());

	viewModel->SetHudVisible(true);
	TestEqual(TEXT("같은 값은 무시"), recorder.fields.Num(), 0);

	viewModel->SetHudVisible(false);
	TestEqual(TEXT("숨김 알림"), recorder.CountOf(EPlayerStatusField::HudVisible), 1);
	TestFalse(TEXT("숨김 상태"), viewModel->IsHudVisible());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPlayerStatusGaugeTest, "Windless.UI.Status.Gauge",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FPlayerStatusGaugeTest::RunTest(const FString& Parameters)
{
	UPlayerStatusViewModel* viewModel = NewObject<UPlayerStatusViewModel>();
	FStatusFieldRecorder recorder;
	recorder.Watch(viewModel);

	/* 스태미나 */
	viewModel->SetStamina({ 40.f, 0.f, 100.f });
	TestEqual(TEXT("스태미나 비율"), viewModel->GetStaminaPercent(), 0.4f);
	TestEqual(TEXT("스태미나 문구"), viewModel->GetStamina().GetText().ToString(), FString(TEXT("40/100")));

	/* 최대 값만 바뀌어도 알림 */
	viewModel->SetStamina({ 40.f, 0.f, 200.f });
	TestEqual(TEXT("최대 값 변경 알림"), recorder.CountOf(EPlayerStatusField::Stamina), 2);
	TestEqual(TEXT("바뀐 비율"), viewModel->GetStaminaPercent(), 0.2f);

	/* 혼돈 */
	TestEqual(TEXT("혼돈 0은 절반"), viewModel->GetChaosPercent(), 0.5f);
	viewModel->SetChaos({ 50.f, -100.f, 100.f });
	TestEqual(TEXT("혼돈 비율"), viewModel->GetChaosPercent(), 0.75f);
	TestEqual(TEXT("혼돈 문구"), viewModel->GetChaos().GetText().ToString(), FString(TEXT("50/100")));

	/* 범위가 없는 게이지 */
	TestEqual(TEXT("범위 0은 지정한 값"), FStatusGauge().GetPercent(0.5f), 0.5f);

	/* 체력 문구 */
	viewModel->SetHealthPercent(0.75f);
	TestEqual(TEXT("체력 문구"), viewModel->GetHealthText().ToString(), FString(TEXT("75%")));
	return true;
}

#endif