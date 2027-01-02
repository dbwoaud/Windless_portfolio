#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/ViewModel/QuickSlotViewModel.h"
#include "Algo/Count.h"
#include "Engine/Texture2D.h"

namespace
{
	struct FQuickSlotFieldRecorder
	{
		TArray<uint8> fields;

		void Watch(UWindlessViewModel* viewModel)
		{
			viewModel->onFieldChanged.AddLambda([this](uint8 field) { fields.Add(field); });
		}

		int32 CountOf(EQuickSlotFieldKind kind, EQuickSlot quickSlot) const
		{
			return Algo::Count(fields, UQuickSlotViewModel::MakeField(kind, UQuickSlotViewModel::GetSlotIndex(quickSlot)));
		}
	};
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FQuickSlotFieldMapTest, "Windless.UI.QuickSlot.FieldMap",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FQuickSlotFieldMapTest::RunTest(const FString& Parameters)
{
	/* 종류와 칸은 필드 번호와 서로 왕복하고, 번호는 겹치지 않음 */
	TSet<uint8> usedFields;
	for (uint8 k = 0; k < static_cast<uint8>(EQuickSlotFieldKind::Count); ++k)
	{
		for (uint8 s = static_cast<uint8>(EQuickSlot::EQS_Recovery); s < static_cast<uint8>(EQuickSlot::EQS_MAX); ++s)
		{
			const EQuickSlotFieldKind kind = (EQuickSlotFieldKind)k;
			const EQuickSlot quickSlot = static_cast<EQuickSlot>(s);
			const uint8 field = UQuickSlotViewModel::MakeField(kind, UQuickSlotViewModel::GetSlotIndex(quickSlot));

			TestTrue(*FString::Printf(TEXT("종류 왕복 %d-%d"), k, s), UQuickSlotViewModel::GetFieldKind(field) == kind);
			TestTrue(*FString::Printf(TEXT("칸 왕복 %d-%d"), k, s), UQuickSlotViewModel::GetFieldSlot(field) == quickSlot);
			usedFields.Add(field);
		}
	}
	TestEqual(TEXT("필드 번호가 겹치지 않음"), usedFields.Num(), 15);

	/* 칸이 아닌 값 */
	TestEqual(TEXT("None은 칸이 아님"), UQuickSlotViewModel::GetSlotIndex(EQuickSlot::EQS_None), static_cast<int32>(INDEX_NONE));
	TestEqual(TEXT("MAX는 칸이 아님"), UQuickSlotViewModel::GetSlotIndex(EQuickSlot::EQS_MAX), static_cast<int32>(INDEX_NONE));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FQuickSlotChangeOnlyTest, "Windless.UI.QuickSlot.ChangeOnly",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FQuickSlotChangeOnlyTest::RunTest(const FString& Parameters)
{
	UQuickSlotViewModel* viewModel = NewObject<UQuickSlotViewModel>();
	UTexture2D* icon = UTexture2D::CreateTransient(4, 4);
	FQuickSlotFieldRecorder recorder;
	recorder.Watch(viewModel);

	/* 빈 칸을 다시 비우면 알리지 않음 */
	viewModel->SetContent(EQuickSlot::EQS_Consume1, nullptr, 0);
	TestEqual(TEXT("빈 칸 유지는 무시"), recorder.fields.Num(), 0);

	/* 등록한 칸만 알림 */
	viewModel->SetContent(EQuickSlot::EQS_Consume1, icon, 3);
	TestEqual(TEXT("등록 알림 1회"), recorder.CountOf(EQuickSlotFieldKind::Content, EQuickSlot::EQS_Consume1), 1);
	TestEqual(TEXT("다른 칸은 알리지 않음"), recorder.fields.Num(), 1);

	/* 수량만 바뀌어도 알리고, 같으면 무시 */
	viewModel->SetContent(EQuickSlot::EQS_Consume1, icon, 2);
	viewModel->SetContent(EQuickSlot::EQS_Consume1, icon, 2);
	TestEqual(TEXT("수량 변경 알림"), recorder.CountOf(EQuickSlotFieldKind::Content, EQuickSlot::EQS_Consume1), 2);
	TestEqual(TEXT("저장된 수량"), viewModel->GetContent(EQuickSlot::EQS_Consume1).count, 2);
	TestTrue(TEXT("저장된 아이콘"), viewModel->GetContent(EQuickSlot::EQS_Consume1).icon == icon);

	/* 쿨타임은 등록 내용과 별개로 알림 */
	recorder.fields.Reset();
	viewModel->SetCooldownRatio(EQuickSlot::EQS_Consume1, 0.f);
	TestEqual(TEXT("쿨타임 없음은 무시"), recorder.fields.Num(), 0);
	viewModel->SetCooldownRatio(EQuickSlot::EQS_Consume1, 0.5f);
	TestEqual(TEXT("쿨타임 알림"), recorder.CountOf(EQuickSlotFieldKind::Cooldown, EQuickSlot::EQS_Consume1), 1);
	TestEqual(TEXT("등록 내용은 알리지 않음"), recorder.fields.Num(), 1);

	/* 칸이 아닌 값은 무시 */
	viewModel->SetContent(EQuickSlot::EQS_None, icon, 1);
	TestEqual(TEXT("None은 무시"), recorder.fields.Num(), 1);
	TestEqual(TEXT("None 조회는 빈 값"), viewModel->GetContent(EQuickSlot::EQS_None).count, 0);

	/* 전체 반영 */
	recorder.fields.Reset();
	viewModel->BroadcastAll();
	TestEqual(TEXT("필드 15개 알림"), recorder.fields.Num(), 15);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FQuickSlotSelectionTest, "Windless.UI.QuickSlot.Selection",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FQuickSlotSelectionTest::RunTest(const FString& Parameters)
{
	UQuickSlotViewModel* viewModel = NewObject<UQuickSlotViewModel>();
	FQuickSlotFieldRecorder recorder;
	recorder.Watch(viewModel);

	/* 선택: 1칸만 알림 */
	viewModel->SetSelectedSlot(EQuickSlot::EQS_Recovery);
	TestTrue(TEXT("회복 칸 선택"), viewModel->IsSelected(EQuickSlot::EQS_Recovery));
	TestEqual(TEXT("선택 알림 1회"), recorder.fields.Num(), 1);

	/* 이동: 이전 칸과 새 칸만 알림 */
	recorder.fields.Reset();
	viewModel->SetSelectedSlot(EQuickSlot::EQS_Consume2);
	TestFalse(TEXT("회복 칸 해제"), viewModel->IsSelected(EQuickSlot::EQS_Recovery));
	TestTrue(TEXT("소모품 2 선택"), viewModel->IsSelected(EQuickSlot::EQS_Consume2));
	TestEqual(TEXT("2칸만 알림"), recorder.fields.Num(), 2);

	/* 해제 */
	recorder.fields.Reset();
	viewModel->SetSelectedSlot(EQuickSlot::EQS_None);
	TestFalse(TEXT("모두 해제"), viewModel->IsSelected(EQuickSlot::EQS_Consume2));
	TestEqual(TEXT("해제 알림 1회"), recorder.fields.Num(), 1);
	return true;
}

#endif