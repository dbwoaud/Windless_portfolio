#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Characters/CombatTypes.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSneakAttackTest, "Windless.Combat.SneakAttack",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FSneakAttackTest::RunTest(const FString& Parameters)
{
	using WindlessCombat::IsSneakAttack;

	/* 기습 성립 */
	TestTrue(TEXT("근접 약공격, 비전투, 웅크림: 기습"), IsSneakAttack(EAttackType::EAT_Light, false, true));
	TestTrue(TEXT("강공격도 기습"), IsSneakAttack(EAttackType::EAT_Heavy, false, true));
	TestTrue(TEXT("점프 공격도 기습"), IsSneakAttack(EAttackType::EAT_Jump, false, true));

	/* 기습 불성립 */
	TestFalse(TEXT("원거리는 기습 아님"), IsSneakAttack(EAttackType::EAT_Ranged, false, true));
	TestFalse(TEXT("적이 전투 중이면 기습 아님"), IsSneakAttack(EAttackType::EAT_Light, true, true));
	TestFalse(TEXT("서 있으면 기습 아님"), IsSneakAttack(EAttackType::EAT_Light, false, false));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS