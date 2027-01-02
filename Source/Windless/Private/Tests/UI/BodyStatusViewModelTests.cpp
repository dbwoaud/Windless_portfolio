#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/ViewModel/BodyStatusViewModel.h"
#include "Algo/Count.h"

namespace
{
	struct FBodyFieldRecorder
	{
		TArray<uint8> fields;

		void Watch(UWindlessViewModel* viewModel)
		{
			viewModel->onFieldChanged.AddLambda([this](uint8 field) { fields.Add(field); });
		}

		int32 CountOf(EBodyStatusField field) const
		{
			return Algo::Count(fields, static_cast<uint8>(field));
		}
	};

	FBodyPartView MakeView(float health, float maxHealth, bool bInjured = false, bool bDisabled = false)
	{
		FBodyPartView view;
		view.health = health;
		view.maxHealth = maxHealth;
		view.bInjured = bInjured;
		view.bDisabled = bDisabled;
		return view;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBodyStatusFieldMapTest, "Windless.UI.BodyStatus.FieldMap",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FBodyStatusFieldMapTest::RunTest(const FString& Parameters)
{
	/* 머리 ~ 오른다리는 필드와 서로 왕복 */
	for (int32 i = static_cast<int32>(EBodyPart::EBP_Head); i <= static_cast<int32>(EBodyPart::EBP_RightLeg); ++i)
	{
		const EBodyPart part = static_cast<EBodyPart>(i);
		EBodyStatusField field = EBodyStatusField::Count;
		TestTrue(*FString::Printf(TEXT("부위 %d는 필드가 있음"), i), UBodyStatusViewModel::TryGetPartField(part, field));
		TestEqual(*FString::Printf(TEXT("부위 %d 왕복"), i), UBodyStatusViewModel::GetFieldPart(field), part);
	}

	/* 부위가 아닌 값 */
	EBodyStatusField field = EBodyStatusField::Count;
	TestFalse(TEXT("None은 필드 없음"), UBodyStatusViewModel::TryGetPartField(EBodyPart::EBP_None, field));
	TestFalse(TEXT("MAX는 필드 없음"), UBodyStatusViewModel::TryGetPartField(EBodyPart::EBP_MAX, field));
	TestEqual(TEXT("상태창 필드는 부위 없음"), UBodyStatusViewModel::GetFieldPart(EBodyStatusField::PanelVisible), EBodyPart::EBP_None);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBodyStatusChangeOnlyTest, "Windless.UI.BodyStatus.ChangeOnly",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FBodyStatusChangeOnlyTest::RunTest(const FString& Parameters)
{
	UBodyStatusViewModel* viewModel = NewObject<UBodyStatusViewModel>();
	FBodyFieldRecorder recorder;
	recorder.Watch(viewModel);

	/* 바뀐 부위만 알림 */
	viewModel->SetPart(EBodyPart::EBP_Chest, MakeView(50.f, 100.f));
	TestEqual(TEXT("몸통 알림 1회"), recorder.CountOf(EBodyStatusField::Chest), 1);
	TestEqual(TEXT("다른 부위는 알리지 않음"), recorder.fields.Num(), 1);

	/* 같은 값은 무시 */
	viewModel->SetPart(EBodyPart::EBP_Chest, MakeView(50.f, 100.f));
	TestEqual(TEXT("같은 값은 무시"), recorder.fields.Num(), 1);

	/* 부상 여부만 바뀌어도 알림 */
	viewModel->SetPart(EBodyPart::EBP_Chest, MakeView(50.f, 100.f, true));
	TestEqual(TEXT("부상 변경 알림"), recorder.CountOf(EBodyStatusField::Chest), 2);

	/* 부위가 아닌 값은 무시 */
	viewModel->SetPart(EBodyPart::EBP_None, MakeView(1.f, 1.f));
	TestEqual(TEXT("None은 무시"), recorder.fields.Num(), 2);

	/* 상태창 표시 */
	viewModel->SetPanelVisible(false);
	TestEqual(TEXT("기본값과 같으면 무시"), recorder.CountOf(EBodyStatusField::PanelVisible), 0);
	viewModel->SetPanelVisible(true);
	TestEqual(TEXT("표시 알림"), recorder.CountOf(EBodyStatusField::PanelVisible), 1);

	/* 저장값 */
	TestEqual(TEXT("몸통 체력"), viewModel->GetPart(EBodyPart::EBP_Chest).health, 50.f);
	TestTrue(TEXT("몸통 부상"), viewModel->GetPart(EBodyPart::EBP_Chest).bInjured);
	TestEqual(TEXT("None 조회는 빈 값"), viewModel->GetPart(EBodyPart::EBP_None).maxHealth, 0.f);

	/* 전체 반영 */
	recorder.fields.Reset();
	viewModel->BroadcastAll();
	TestEqual(TEXT("필드 개수만큼 알림"), recorder.fields.Num(), static_cast<int32>(EBodyStatusField::Count));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBodyStatusFormatTest, "Windless.UI.BodyStatus.Format",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FBodyStatusFormatTest::RunTest(const FString& Parameters)
{
	/* 비율 */
	TestEqual(TEXT("절반"), UBodyStatusViewModel::GetHealthPercent(MakeView(50.f, 100.f)), 0.5f);
	TestEqual(TEXT("최대 0이면 0"), UBodyStatusViewModel::GetHealthPercent(MakeView(10.f, 0.f)), 0.f);
	TestEqual(TEXT("1을 넘지 않음"), UBodyStatusViewModel::GetHealthPercent(MakeView(120.f, 100.f)), 1.f);

	/* 색: 파괴 > 부상 > 정상 */
	TestTrue(TEXT("정상은 초록"), UBodyStatusViewModel::GetHealthBarColor(MakeView(100.f, 100.f)).Equals(FLinearColor(0.f, 1.f, 0.f, 1.f)));
	TestTrue(TEXT("부상은 노랑"), UBodyStatusViewModel::GetHealthBarColor(MakeView(50.f, 100.f, true)).Equals(FLinearColor(1.f, 0.85f, 0.1f, 1.f)));
	TestTrue(TEXT("파괴는 부상보다 우선"), UBodyStatusViewModel::GetHealthBarColor(MakeView(0.f, 100.f, true, true)).Equals(FLinearColor(0.25f, 0.f, 0.f, 1.f)));

	/* 텍스트: 반올림 */
	TestEqual(TEXT("현재 / 최대"), UBodyStatusViewModel::GetHealthText(MakeView(49.6f, 100.f)).ToString(), FString(TEXT("50 / 100")));
	return true;
}

#endif