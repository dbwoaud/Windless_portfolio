#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Enemy/AI/EnemyStateRules.h"

using namespace EnemyStateRules;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyStateCombatTest, "Windless.EnemyAI.State.Combat",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyStateCombatTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("추적은 전투"), IsCombatState(EEnemyState::EES_Chasing, false));
	TestTrue(TEXT("공격 대기는 전투"), IsCombatState(EEnemyState::EES_Attacking, false));
	TestTrue(TEXT("교전은 전투"), IsCombatState(EEnemyState::EES_Engaged, false));
	TestTrue(TEXT("경직은 전투"), IsCombatState(EEnemyState::EES_Staggered, false));

	TestTrue(TEXT("조우 관망 중 수색은 전투"), IsCombatState(EEnemyState::EES_Searching, true));
	TestFalse(TEXT("마지막 위치 수색은 비전투"), IsCombatState(EEnemyState::EES_Searching, false));

	TestFalse(TEXT("대기는 비전투"), IsCombatState(EEnemyState::EES_Idle, false));
	TestFalse(TEXT("순찰은 비전투"), IsCombatState(EEnemyState::EES_Patrolling, false));
	TestFalse(TEXT("복귀는 비전투"), IsCombatState(EEnemyState::EES_Returning, false));
	TestFalse(TEXT("사망은 비전투"), IsCombatState(EEnemyState::EES_Dead, false));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyStatePoseRefreshTest, "Windless.EnemyAI.State.PoseRefresh",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyStatePoseRefreshTest::RunTest(const FString& Parameters)
{
	/* 비전투(몽타주 갱신) */
	TestFalse(TEXT("대기"), ShouldAlwaysRefreshPose(EEnemyState::EES_Idle));
	TestFalse(TEXT("순찰"), ShouldAlwaysRefreshPose(EEnemyState::EES_Patrolling));
	TestFalse(TEXT("복귀"), ShouldAlwaysRefreshPose(EEnemyState::EES_Returning));
	TestFalse(TEXT("사망"), ShouldAlwaysRefreshPose(EEnemyState::EES_Dead));
	TestFalse(TEXT("초기화 전"), ShouldAlwaysRefreshPose(EEnemyState::EES_NoState));

	/* 전투(몽타주와 뼈 갱신) */
	TestTrue(TEXT("추적"), ShouldAlwaysRefreshPose(EEnemyState::EES_Chasing));
	TestTrue(TEXT("공격 대기"), ShouldAlwaysRefreshPose(EEnemyState::EES_Attacking));
	TestTrue(TEXT("교전"), ShouldAlwaysRefreshPose(EEnemyState::EES_Engaged));
	TestTrue(TEXT("경직"), ShouldAlwaysRefreshPose(EEnemyState::EES_Staggered));
	TestTrue(TEXT("수색"), ShouldAlwaysRefreshPose(EEnemyState::EES_Searching));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyStateChaseTest, "Windless.EnemyAI.State.Chase",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyStateChaseTest::RunTest(const FString& Parameters)
{
	const float giveUp = 3000.f;
	const float leash = 3000.f;

	/* 추적 포기 */
	TestFalse(TEXT("둘 다 범위 안이면 계속 추적"), ShouldGiveUpChase(1000.f, 1000.f, giveUp, leash, false));
	TestTrue(TEXT("대상이 너무 멀면 포기"), ShouldGiveUpChase(3001.f, 1000.f, giveUp, leash, false));
	TestTrue(TEXT("배치 위치에서 너무 멀면 포기"), ShouldGiveUpChase(1000.f, 3001.f, giveUp, leash, false));
	TestFalse(TEXT("정확히 경계값이면 계속 추적"), ShouldGiveUpChase(3000.f, 3000.f, giveUp, leash, false));
	TestFalse(TEXT("강제 추적 중에는 멀어도 계속"), ShouldGiveUpChase(9999.f, 9999.f, giveUp, leash, true));

	/* 복귀 중 재추적 */
	TestTrue(TEXT("자신과 대상 모두 반경 안이면 재추적"), CanReengageWhileReturning(1000.f, 2000.f, leash));
	TestTrue(TEXT("정확히 경계값이면 재추적"), CanReengageWhileReturning(3000.f, 3000.f, leash));
	TestFalse(TEXT("대상이 반경 밖이면 재추적 안 함"), CanReengageWhileReturning(1000.f, 3001.f, leash));
	TestFalse(TEXT("자신이 반경 밖이면 재추적 안 함"), CanReengageWhileReturning(3001.f, 1000.f, leash));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyStatePatrolTest, "Windless.EnemyAI.State.Patrol",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyStatePatrolTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("처음에는 0번"), NextPatrolIndex(INDEX_NONE, 3), 0);
	TestEqual(TEXT("0번 다음은 1번"), NextPatrolIndex(0, 3), 1);
	TestEqual(TEXT("마지막 다음은 다시 0번"), NextPatrolIndex(2, 3), 0);
	TestEqual(TEXT("지점 1개면 계속 0번"), NextPatrolIndex(0, 1), 0);
	TestEqual(TEXT("경로 없으면 INDEX_NONE"), NextPatrolIndex(INDEX_NONE, 0), static_cast<int32>(INDEX_NONE));
	TestEqual(TEXT("잘못된 음수 인덱스도 0번부터"), NextPatrolIndex(-5, 3), 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyStateEncounterTest, "Windless.EnemyAI.State.Encounter",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyStateEncounterTest::RunTest(const FString& Parameters)
{
	const float chance = 0.85f;
	TestFalse(TEXT("난수가 확률 이하면 즉시 공격"), ShouldHesitateOnEncounter(0.5f, chance));
	TestFalse(TEXT("난수가 확률과 같으면 즉시 공격"), ShouldHesitateOnEncounter(0.85f, chance));
	TestTrue(TEXT("난수가 확률보다 크면 관망"), ShouldHesitateOnEncounter(0.9f, chance));
	TestFalse(TEXT("확률 1이면 항상 즉시 공격"), ShouldHesitateOnEncounter(1.f, 1.f));
	TestTrue(TEXT("확률 0이면 거의 항상 관망"), ShouldHesitateOnEncounter(0.01f, 0.f));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS