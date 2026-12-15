#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Items/Effects/ConsumableEffects.h"

namespace
{
	FPartStatus MakePartStatus(bool bDisabled, bool bHasItemInjury, float health, float maxHealth)
	{
		FPartStatus status;
		status.bDisabled = bDisabled;
		status.bHasItemInjury = bHasItemInjury;
		status.health = health;
		status.maxHealth = maxHealth;
		return status;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemEffectPartKindTest, "Windless.Inventory.ItemEffect.PartKind",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemEffectPartKindTest::RunTest(const FString& Parameters)
{
	/* 부위 효과 */
	TestTrue(TEXT("체력 회복은 부위 효과"), FHealHPEffect().TargetsBodyPart());
	TestTrue(TEXT("부상 치료는 부위 효과"), FCureInjuryEffect().TargetsBodyPart());
	TestTrue(TEXT("부위 부활은 부위 효과"), FRevivePartEffect().TargetsBodyPart());

	/* 비부위 효과 */
	TestFalse(TEXT("혼돈 회복은 부위 무관"), FRecoverChaosEffect().TargetsBodyPart());
	TestFalse(TEXT("체온 상승은 부위 무관"), FBodyHeatEffect().TargetsBodyPart());
	TestFalse(TEXT("재화 지급은 부위 무관"), FGiveMoneyEffect().TargetsBodyPart());
	TestFalse(TEXT("수리 도구는 부위 무관"), FRepairToolEffect().TargetsBodyPart());
	TestFalse(TEXT("빛나는 돌은 부위 무관"), FSpawnLightStoneEffect().TargetsBodyPart());

	/* 자동 부위 선택 */
	TestTrue(TEXT("체력 회복은 가장 다친 부위 자동 선택"), FHealHPEffect().PrefersMostDamagedPart());
	TestFalse(TEXT("부상 치료는 자동 선택 안 함"), FCureInjuryEffect().PrefersMostDamagedPart());
	TestFalse(TEXT("부위 부활은 자동 선택 안 함"), FRevivePartEffect().PrefersMostDamagedPart());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemEffectPartTargetTest, "Windless.Inventory.ItemEffect.PartTarget",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemEffectPartTargetTest::RunTest(const FString& Parameters)
{
	const FPartStatus hurt = MakePartStatus(false, false, 40.f, 100.f);
	const FPartStatus full = MakePartStatus(false, false, 100.f, 100.f);
	const FPartStatus destroyed = MakePartStatus(true, false, 0.f, 100.f);
	const FPartStatus injured = MakePartStatus(false, true, 100.f, 100.f);

	/* 체력 회복 */
	const FHealHPEffect heal;
	TestTrue(TEXT("회복: 다친 부위 가능"), heal.CanApplyToPart(hurt));
	TestFalse(TEXT("회복: 체력 가득한 부위 불가"), heal.CanApplyToPart(full));
	TestFalse(TEXT("회복: 파괴된 부위 불가"), heal.CanApplyToPart(destroyed));

	/* 부상 치료 */
	const FCureInjuryEffect cure;
	TestTrue(TEXT("치료: 해당 부상 있는 부위 가능"), cure.CanApplyToPart(injured));
	TestFalse(TEXT("치료: 부상 없는 부위 불가"), cure.CanApplyToPart(hurt));

	/* 부위 부활 */
	const FRevivePartEffect revive;
	TestTrue(TEXT("부활: 파괴된 부위 가능"), revive.CanApplyToPart(destroyed));
	TestFalse(TEXT("부활: 살아 있는 부위 불가"), revive.CanApplyToPart(hurt));

	/* 비부위 효과는 어떤 상태에도 불가 */
	const FRecoverChaosEffect chaos;
	TestFalse(TEXT("혼돈 회복: 다친 부위에도 불가"), chaos.CanApplyToPart(hurt));
	TestFalse(TEXT("혼돈 회복: 파괴된 부위에도 불가"), chaos.CanApplyToPart(destroyed));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS