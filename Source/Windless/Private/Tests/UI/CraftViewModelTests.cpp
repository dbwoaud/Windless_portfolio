#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/ViewModel/CraftViewModel.h"

namespace
{
	FCraftRecipeEntry MakeRecipeEntry(FName recipeId, int32 maxCount, ECraftBlockReason reason = ECraftBlockReason::ECBR_None)
	{
		FCraftRecipeEntry entry;
		entry.recipeId = recipeId;
		entry.maxCraftableCount = maxCount;
		entry.blockReason = reason;
		entry.bCraftable = (reason == ECraftBlockReason::ECBR_None);
		return entry;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCraftViewSelectionTest, "Windless.UI.Craft.Selection",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FCraftViewSelectionTest::RunTest(const FString& Parameters)
{
	const FName bandage(TEXT("Bandage"));
	const FName splint(TEXT("Splint"));
	UCraftViewModel* viewModel = NewObject<UCraftViewModel>();

	/* 첫 번째 레시피 */
	viewModel->SetEntries({ MakeRecipeEntry(bandage, 5), MakeRecipeEntry(splint, 3) });
	TestTrue(TEXT("첫 번째 선택"), viewModel->GetSelectedRecipeId() == bandage);

	/* 레시피 목록 갱신 */
	viewModel->SelectRecipe(splint);
	viewModel->SetCraftCount(3);
	viewModel->SetEntries({ MakeRecipeEntry(bandage, 5), MakeRecipeEntry(splint, 2) });
	TestTrue(TEXT("선택 유지"), viewModel->GetSelectedRecipeId() == splint);
	TestEqual(TEXT("수량은 최대치로 줄임"), viewModel->GetCraftCount(), 2);

	/* 고른 레시피가 사라지면 첫 번째 레시피 */
	viewModel->SetEntries({ MakeRecipeEntry(bandage, 5) });
	TestTrue(TEXT("첫 번째로 이동"), viewModel->GetSelectedRecipeId() == bandage);
	TestEqual(TEXT("수량 초기화"), viewModel->GetCraftCount(), 1);

	/* 빈 분류 */
	viewModel->SetCategory(ECraftCategory::ECC_Tool);
	viewModel->SetEntries({});
	TestTrue(TEXT("선택 없음"), viewModel->GetSelectedEntry() == nullptr);
	TestFalse(TEXT("제작 불가"), viewModel->CanCraft());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCraftViewCountTest, "Windless.UI.Craft.Count",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FCraftViewCountTest::RunTest(const FString& Parameters)
{
	UCraftViewModel* viewModel = NewObject<UCraftViewModel>();
	viewModel->SetEntries({ MakeRecipeEntry(TEXT("Bandage"), 5), MakeRecipeEntry(TEXT("Splint"), 3) });

	TArray<uint8> fields;
	viewModel->onFieldChanged.AddLambda([&fields](uint8 field) { fields.Add(field); });

	/* 범위 제한 */
	viewModel->SetCraftCount(99);
	TestEqual(TEXT("최대치까지"), viewModel->GetCraftCount(), 5);
	TestEqual(TEXT("수량 문구"), viewModel->GetCountText().ToString(), FString(TEXT("5 / 5")));
	viewModel->SetCraftCount(0);
	TestEqual(TEXT("최소 1"), viewModel->GetCraftCount(), 1);

	/* 수량 변경 */
	fields.Reset();
	viewModel->SetCraftCount(1);
	TestEqual(TEXT("한 번만 알림"), fields.Num(), 1);
	TestTrue(TEXT("수량 필드"), fields.Num() == 1 && fields[0] == static_cast<uint8>(ECraftField::Count));

	/* 수량 초기화 */
	viewModel->SetCraftCount(4);
	viewModel->SelectRecipe(TEXT("Splint"));
	TestEqual(TEXT("수량 1로"), viewModel->GetCraftCount(), 1);
	TestEqual(TEXT("새 최대치"), viewModel->GetMaxCount(), 3);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCraftViewBlockReasonTest, "Windless.UI.Craft.BlockReason",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FCraftViewBlockReasonTest::RunTest(const FString& Parameters)
{
	UCraftViewModel* viewModel = NewObject<UCraftViewModel>();

	/* 제작 가능 */
	viewModel->SetEntries({ MakeRecipeEntry(TEXT("Bandage"), 1) });
	TestTrue(TEXT("제작 가능"), viewModel->CanCraft());
	TestTrue(TEXT("사유 없음"), viewModel->GetBlockReasonText().IsEmpty());

	/* 재료 부족 */
	viewModel->SetEntries({ MakeRecipeEntry(TEXT("Bandage"), 0, ECraftBlockReason::ECBR_NoMaterial) });
	TestFalse(TEXT("제작 불가"), viewModel->CanCraft());
	TestEqual(TEXT("재료 부족 문구"), viewModel->GetBlockReasonText().ToString(), FString(TEXT("재료가 부족합니다")));
	TestEqual(TEXT("최대치는 최소 1"), viewModel->GetCountText().ToString(), FString(TEXT("1 / 1")));

	/* 창고 등급 */
	viewModel->SetEntries({ MakeRecipeEntry(TEXT("Storage"), 0, ECraftBlockReason::ECBR_GradeMismatch) });
	TestEqual(TEXT("등급 문구"), viewModel->GetBlockReasonText().ToString(), FString(TEXT("이전 등급 창고가 필요합니다")));
	return true;

	/* 소지 한도 */
	viewModel->SetEntries({ MakeRecipeEntry(TEXT("Splint"), 0, ECraftBlockReason::ECBR_CarryLimit) });
	TestEqual(TEXT("소지 한도 문구"), viewModel->GetBlockReasonText().ToString(), FString(TEXT("소지 한도를 초과합니다")));
}

#endif