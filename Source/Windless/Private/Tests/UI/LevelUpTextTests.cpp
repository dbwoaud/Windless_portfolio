#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/SavePoint/LevelUpText.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLevelUpStatLinesTest, "Windless.UI.LevelUp.Stats",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FLevelUpStatLinesTest::RunTest(const FString& Parameters)
{
	WindlessLevelUpText::FLevelUpSource source;
	source.headHealth = 40.f;
	source.chestHealth = 100.f;
	source.leftArmHealth = 60.f;
	source.rightLegHealth = 70.f;
	source.stamina = 100.f;
	source.attackPower = 10.f;
	source.willPower = 40.f;

	const TArray<FString> lines = WindlessLevelUpText::MakeStatLines(source);
	if (!TestEqual(TEXT("스탯은 9줄"), lines.Num(), 9))
		return false;

	/* 부위마다 증가량이 다름 */
	TestEqual(TEXT("머리 +2"), lines[0], FString(TEXT("머리 체력\t40 -> 42")));
	TestEqual(TEXT("가슴 +5"), lines[1], FString(TEXT("가슴 체력\t100 -> 105")));
	TestEqual(TEXT("왼팔 +3"), lines[2], FString(TEXT("왼팔 체력\t60 -> 63")));
	TestEqual(TEXT("오른다리 +3"), lines[5], FString(TEXT("오른다리 체력\t70 -> 73")));

	/* 스탯 */
	TestEqual(TEXT("스태미나 +5"), lines[6], FString(TEXT("스태미나\t100 -> 105")));
	TestEqual(TEXT("공격력 +2"), lines[7], FString(TEXT("공격력\t10 -> 12")));
	TestEqual(TEXT("정신력 +2"), lines[8], FString(TEXT("정신력\t40 -> 42")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLevelUpInventoryLineTest, "Windless.UI.LevelUp.InventorySize",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FLevelUpInventoryLineTest::RunTest(const FString& Parameters)
{
	/* 칸이 늘지 않는 레벨 */
	TestTrue(TEXT("1 -> 2는 변화 없음"), WindlessLevelUpText::MakeInventoryLine(1).IsEmpty());
	TestTrue(TEXT("6 -> 7은 변화 없음"), WindlessLevelUpText::MakeInventoryLine(6).IsEmpty());

	/* 5레벨마다 세로, 15레벨마다 가로도 증가 */
	TestEqual(TEXT("5 -> 6은 세로 증가"), WindlessLevelUpText::MakeInventoryLine(5), FString(TEXT("소지품 6x6 -> 6x7")));
	TestEqual(TEXT("15 -> 16은 둘 다 증가"), WindlessLevelUpText::MakeInventoryLine(15), FString(TEXT("소지품 6x8 -> 7x9")));
	return true;
}

#endif