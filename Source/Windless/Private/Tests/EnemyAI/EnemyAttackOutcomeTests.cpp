#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Enemy/AI/EnemyCombatRuntime.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyAttackOutcomeTest, "Windless.EnemyAI.State.AttackOutcome",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyAttackOutcomeTest::RunTest(const FString& Parameters)
{
	FEnemyAttackOutcome outcome;
	EEnemyLastAct lastAct = EEnemyLastAct::ELA_ComboEnd;

	/* 아무것도 닿지 않음(헛방) */
	outcome.Begin(false);
	TestTrue(TEXT("헛방은 기록함"), outcome.TryGetLastAct(lastAct));
	TestEqual(TEXT("헛방"), lastAct, EEnemyLastAct::ELA_Whiff);

	/* 약공격 적중 */
	outcome.Begin(false);
	outcome.bTouched = true;
	outcome.bLanded = true;
	TestTrue(TEXT("약공격 적중은 기록함"), outcome.TryGetLastAct(lastAct));
	TestEqual(TEXT("약공격 적중"), lastAct, EEnemyLastAct::ELA_LightHit);

	/* 강공격 적중 */
	outcome.Begin(true);
	outcome.bTouched = true;
	outcome.bLanded = true;
	TestTrue(TEXT("강공격 적중은 기록함"), outcome.TryGetLastAct(lastAct));
	TestEqual(TEXT("강공격 적중"), lastAct, EEnemyLastAct::ELA_HeavyHit);

	/* 닿았지만 대미지 없음(가드, 무적) */
	outcome.Begin(true);
	outcome.bTouched = true;
	TestFalse(TEXT("가드, 무적에 막히면 기록하지 않음"), outcome.TryGetLastAct(lastAct));

	/* Begin은 이전 결과를 지움 */
	outcome.bTouched = true;
	outcome.bLanded = true;
	outcome.Begin(false);
	TestFalse(TEXT("Begin 후 닿음 초기화"), outcome.bTouched);
	TestFalse(TEXT("Begin 후 적중 초기화"), outcome.bLanded);
	TestFalse(TEXT("Begin 인자로 강공격 여부 설정"), outcome.bHeavy);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS