#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/ItemInfoText.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemInfoCategoryTest, "Windless.UI.ItemInfo.Category",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemInfoCategoryTest::RunTest(const FString& Parameters)
{
	FItemData data;
	data.category = EItemCategory::EIC_Equipment;
	data.grade = EItemGrade::EIG_Rare;
	data.width = 2;
	data.height = 3;
	TestEqual(TEXT("분류 문구"), WindlessItemInfo::MakeCategoryLine(data), FString(TEXT("장비  |  희귀  |  2 x 3칸")));

	/* 이름이 없는 값 */
	TestEqual(TEXT("재화는 기타"), WindlessItemInfo::GetCategoryName(EItemCategory::EIC_Currency), FString(TEXT("기타")));
	TestEqual(TEXT("범위 밖 등급"), WindlessItemInfo::GetGradeName(static_cast<EItemGrade>(99)), FString(TEXT("-")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemInfoEquipmentTest, "Windless.UI.ItemInfo.Equipment",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemInfoEquipmentTest::RunTest(const FString& Parameters)
{
	FItemData data;
	data.category = EItemCategory::EIC_Equipment;
	data.maxDurability = 100.f;
	data.attackPowerBonus = 15.f;
	data.maxLimbHPBonus = 20.f;
	data.effectAmount = 30.f;
	data.cooldown = 5.f;

	WindlessItemInfo::FItemInfoSource source;
	source.durability = 80.f;
	source.castTime = 1.f;

	const TArray<FString> lines = WindlessItemInfo::MakeStatLines(data, source);
	if (!TestEqual(TEXT("장비는 3줄"), lines.Num(), 3))
		return false;

	TestEqual(TEXT("내구도"), lines[0], FString(TEXT("내구도  80 / 100")));
	TestEqual(TEXT("공격력"), lines[1], FString(TEXT("공격력  +15")));
	TestEqual(TEXT("부위 생명력"), lines[2], FString(TEXT("부위 생명력  +20")));

	/* 내구도 0 */
	source.durability = 0.f;
	TestEqual(TEXT("파괴 표시"), WindlessItemInfo::MakeStatLines(data, source)[0], FString(TEXT("내구도  0 / 100  [파괴됨]")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemInfoConsumableTest, "Windless.UI.ItemInfo.Consumable",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemInfoConsumableTest::RunTest(const FString& Parameters)
{
	FItemData data;
	data.category = EItemCategory::EIC_Consumable;
	data.effectAmount = 30.f;
	data.cooldown = 10.f;
	data.useTime = 9.f;
	data.bStackable = true;
	data.maxStack = 5;

	WindlessItemInfo::FItemInfoSource source;
	source.castTime = 1.5f;
	source.stackCount = 3;

	const TArray<FString> lines = WindlessItemInfo::MakeStatLines(data, source);
	if (!TestEqual(TEXT("소비 아이템은 4줄"), lines.Num(), 4))
		return false;

	TestEqual(TEXT("효과량"), lines[0], FString(TEXT("효과량  30")));
	TestEqual(TEXT("시전 시간"), lines[1], FString(TEXT("시전 시간  1.5초")));
	TestEqual(TEXT("재사용 대기"), lines[2], FString(TEXT("재사용 대기  10.0초")));
	TestEqual(TEXT("수량"), lines[3], FString(TEXT("수량  3 / 5")));

	/* 값이 없는 줄은 생략 */
	source.castTime = 0.f;
	data.cooldown = 0.f;
	TestEqual(TEXT("0인 항목은 생략"), WindlessItemInfo::MakeStatLines(data, source).Num(), 2);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemInfoCarryLimitTest, "Windless.UI.ItemInfo.CarryLimit",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemInfoCarryLimitTest::RunTest(const FString& Parameters)
{
	FItemData data;
	data.category = EItemCategory::EIC_Material;
	WindlessItemInfo::FItemInfoSource source;
	source.carryCount = 3;

	/* 제한 없음 */
	TestEqual(TEXT("한도 0이면 표시하지 않음"), WindlessItemInfo::MakeStatLines(data, source).Num(), 0);

	/* 한도 미만 */
	source.carryLimit = 5;
	TArray<FString> lines = WindlessItemInfo::MakeStatLines(data, source);
	if (!TestEqual(TEXT("한도 1줄"), lines.Num(), 1))
		return false;
	TestEqual(TEXT("한도 미만"), lines[0], FString(TEXT("소지 한도  3 / 5")));

	/* 한도 도달 + 버릴 수 없는 아이템은 마지막 줄 */
	source.carryCount = 5;
	data.bDroppable = false;
	lines = WindlessItemInfo::MakeStatLines(data, source);
	if (!TestEqual(TEXT("2줄"), lines.Num(), 2))
		return false;
	TestEqual(TEXT("한도 도달"), lines[0], FString(TEXT("소지 한도  5 / 5  [한도 도달]")));
	TestEqual(TEXT("버리기 불가"), lines[1], FString(TEXT("버릴 수 없는 아이템")));
	return true;
}

#endif