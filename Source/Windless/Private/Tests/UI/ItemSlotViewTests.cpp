#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/ItemSlotView.h"
#include "Engine/Texture2D.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemSlotIconTest, "Windless.UI.ItemSlot.Icon",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemSlotIconTest::RunTest(const FString& Parameters)
{
	FItemData data;
	data.itemName = FText::FromString(TEXT("녹슨 한손검"));
	WindlessItemSlot::FItemSlotSource source;

	/* 아이콘이 없으면 이름을 적음 */
	WindlessItemSlot::FItemSlotView view = WindlessItemSlot::MakeView(data, source);
	TestTrue(TEXT("아이템 있음"), view.bHasItem);
	TestEqual(TEXT("이름 표시"), view.label.ToString(), FString(TEXT("녹슨 한손검")));
	TestEqual(TEXT("회전 없음"), view.iconAngle, 0.f);

	/* 아이콘이 있으면 이름을 적지 않음 */
	data.icon = UTexture2D::CreateTransient(4, 4);
	source.bRotated = true;
	view = WindlessItemSlot::MakeView(data, source);
	TestTrue(TEXT("아이콘 전달"), view.icon == data.icon);
	TestTrue(TEXT("이름 없음"), view.label.IsEmpty());
	TestEqual(TEXT("회전하면 90도"), view.iconAngle, 90.f);

	/* 인벤토리가 없으면 빈 칸 */
	TestFalse(TEXT("빈 칸"), WindlessItemSlot::ReadView(nullptr, 1).bHasItem);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemSlotQuantityTest, "Windless.UI.ItemSlot.Quantity",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemSlotQuantityTest::RunTest(const FString& Parameters)
{
	using WindlessItemSlot::MakeGridQuantity;

	/* 한도 없음 */
	TestTrue(TEXT("1개는 숨김"), MakeGridQuantity(1, 1, 0).IsEmpty());
	TestEqual(TEXT("2개부터 표시"), MakeGridQuantity(3, 3, 0).ToString(), FString(TEXT("3")));

	/* 한도 있음 */
	TestEqual(TEXT("1개여도 한도 표시"), MakeGridQuantity(1, 1, 5).ToString(), FString(TEXT("(1/5)")));
	TestEqual(TEXT("수량과 한도"), MakeGridQuantity(2, 3, 5).ToString(), FString(TEXT("2  (3/5)")));

	/* 한도 도달 */
	WindlessItemSlot::FItemSlotSource source;
	source.carryCount = 5;
	TestFalse(TEXT("한도 없으면 도달 아님"), WindlessItemSlot::MakeView(FItemData(), source).bCarryLimitReached);
	source.carryLimit = 6;
	TestFalse(TEXT("한도 미만"), WindlessItemSlot::MakeView(FItemData(), source).bCarryLimitReached);
	source.carryLimit = 5;
	TestTrue(TEXT("한도 도달"), WindlessItemSlot::MakeView(FItemData(), source).bCarryLimitReached);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemSlotDurabilityTest, "Windless.UI.ItemSlot.Durability",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemSlotDurabilityTest::RunTest(const FString& Parameters)
{
	FItemData data;
	WindlessItemSlot::FItemSlotSource source;

	/* 내구도가 없는 아이템은 0이어도 파손이 아님 */
	WindlessItemSlot::FItemSlotView view = WindlessItemSlot::MakeView(data, source);
	TestFalse(TEXT("내구도 없음"), view.bHasDurability);
	TestFalse(TEXT("파손 아님"), view.bBroken);

	/* 비율 */
	data.maxDurability = 100.f;
	source.durability = 25.f;
	view = WindlessItemSlot::MakeView(data, source);
	TestTrue(TEXT("내구도 있음"), view.bHasDurability);
	TestEqual(TEXT("비율"), view.durabilityPercent, 0.25f);
	TestFalse(TEXT("남아 있으면 파손 아님"), view.bBroken);

	/* 파손 */
	source.durability = 0.f;
	TestTrue(TEXT("0이면 파손"), WindlessItemSlot::MakeView(data, source).bBroken);
	return true;
}

#endif