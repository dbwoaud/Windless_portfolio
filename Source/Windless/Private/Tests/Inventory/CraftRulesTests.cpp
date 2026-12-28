#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Items/Crafts/CraftRules.h"

namespace
{
	FCraftIngredient MakeCraftIngredient(FName itemId, int32 quantity)
	{
		FCraftIngredient ingredient;
		ingredient.itemId = itemId;
		ingredient.quantity = quantity;
		return ingredient;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCraftMaterialLimitTest, "Windless.Inventory.Craft.MaterialLimit",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FCraftMaterialLimitTest::RunTest(const FString& Parameters)
{
	const FName moss(TEXT("Moss"));
	const FName sap(TEXT("Sap"));
	const auto getOwned = [moss, sap](FName itemId) { return itemId == moss ? 5 : (itemId == sap ? 7 : 0); };

	/* 가장 부족한 재료 기준 */
	TestEqual(TEXT("이끼 5/1, 진액 7/3: 2회"),
		WindlessCraft::GetMaterialLimit({ MakeCraftIngredient(moss, 1), MakeCraftIngredient(sap, 3) }, getOwned), 2);

	/* 같은 재료가 두 줄이면 합산 */
	TestEqual(TEXT("이끼 5/(2+1): 1회"),
		WindlessCraft::GetMaterialLimit({ MakeCraftIngredient(moss, 2), MakeCraftIngredient(moss, 1) }, getOwned), 1);

	/* 제작 불가 */
	TestEqual(TEXT("없는 재료"), WindlessCraft::GetMaterialLimit({ MakeCraftIngredient(TEXT("Brass"), 1) }, getOwned), 0);
	TestEqual(TEXT("재료 목록 없음"), WindlessCraft::GetMaterialLimit({}, getOwned), 0);
	TestEqual(TEXT("재료 ID 없음"), WindlessCraft::GetMaterialLimit({ MakeCraftIngredient(NAME_None, 1) }, getOwned), 0);
	TestEqual(TEXT("필요 개수 0"), WindlessCraft::GetMaterialLimit({ MakeCraftIngredient(moss, 0) }, getOwned), 0);
	return true;
}

#endif