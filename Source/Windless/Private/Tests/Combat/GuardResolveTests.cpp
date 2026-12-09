#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Characters/CombatTypes.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGuardResolveTest, "Windless.Combat.Guard.Resolve",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FGuardResolveTest::RunTest(const FString& Parameters)
{
	/* 완전 가드: 가드 수치 >= 대미지 */
	{
		const FGuardResult r = WindlessCombat::ResolveGuard(20.f, 30.f, 50.f);
		TestTrue(TEXT("완전 가드: 막음"), r.bBlocked && !r.bGuardBroken);
		TestEqual(TEXT("완전 가드: 스태미나 소모 없음"), r.staminaCost, 0.f);
		TestEqual(TEXT("완전 가드: 잔여 대미지 없음"), r.residualDamage, 0.f);
	}

	/* 스태미나 흡수 */
	{
		const FGuardResult r = WindlessCombat::ResolveGuard(50.f, 30.f, 100.f);
		TestTrue(TEXT("흡수: 브레이크 없음"), !r.bGuardBroken);
		TestEqual(TEXT("흡수: 초과분만큼 스태미나 소모"), r.staminaCost, 20.f);
		TestEqual(TEXT("흡수: 잔여 대미지 없음"), r.residualDamage, 0.f);
	}

	/* 경계: 스태미나 = 비용이면 브레이크(초과일 때만 흡수) */
	{
		const FGuardResult r = WindlessCombat::ResolveGuard(50.f, 30.f, 20.f);
		TestTrue(TEXT("스태미나 = 비용: 가드 브레이크"), r.bGuardBroken);
		TestEqual(TEXT("스태미나 = 비용: 남은 스태미나 전부 소모"), r.staminaCost, 20.f);
		TestEqual(TEXT("스태미나 = 비용: 잔여 대미지 0"), r.residualDamage, 0.f);
	}

	/* 스태미나 부족 */
	{
		const FGuardResult r = WindlessCombat::ResolveGuard(50.f, 30.f, 5.f);
		TestTrue(TEXT("부족: 가드 브레이크"), r.bGuardBroken);
		TestEqual(TEXT("부족: 남은 스태미나만 소모"), r.staminaCost, 5.f);
		TestEqual(TEXT("부족: 못 막은 만큼 잔여 대미지"), r.residualDamage, 15.f);
	}

	/* 스태미나 0 */
	{
		const FGuardResult r = WindlessCombat::ResolveGuard(50.f, 30.f, 0.f);
		TestTrue(TEXT("스태미나 0: 가드 브레이크"), r.bGuardBroken);
		TestEqual(TEXT("스태미나 0: 초과분 전부 잔여"), r.residualDamage, 20.f);
	}
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS