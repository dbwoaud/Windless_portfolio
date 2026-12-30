#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Enemy/AI/EnemyInterrupt.h"

/* 경직 중 재피격 */

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyHitRehitTest, "Windless.EnemyAI.Hit.Rehit",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyHitRehitTest::RunTest(const FString& Parameters)
{
	using EnemyInterrupt::ResolveRehit;
	const EEnemyInterrupt none = EEnemyInterrupt::EIN_None;
	const EEnemyInterrupt weak = EEnemyInterrupt::EIN_StaggerWeak;
	const EEnemyInterrupt strong = EEnemyInterrupt::EIN_StaggerStrong;

	/* 경직이 아닐 때 */
	TestTrue(TEXT("평소 + 약한 결정: 시작"), ResolveRehit(none, EStaggerResult::ESR_Weak) == EInterruptHitAction::EIHA_Begin);
	TestTrue(TEXT("평소 + 강한 결정: 시작"), ResolveRehit(none, EStaggerResult::ESR_Strong) == EInterruptHitAction::EIHA_Begin);
	TestTrue(TEXT("평소 + 버팀: 변화 없음"), ResolveRehit(none, EStaggerResult::ESR_Endure) == EInterruptHitAction::EIHA_None);
	TestTrue(TEXT("평소 + 예고 0.50 미만: 변화 없음"), ResolveRehit(none, EStaggerResult::ESR_ShortWindup) == EInterruptHitAction::EIHA_None);

	/* 경직 세기와 결정 */
	TestTrue(TEXT("약 중 약: 시간 다시 시작"), ResolveRehit(weak, EStaggerResult::ESR_Weak) == EInterruptHitAction::EIHA_Restart);
	TestTrue(TEXT("약 중 강: 강한 경직으로"), ResolveRehit(weak, EStaggerResult::ESR_Strong) == EInterruptHitAction::EIHA_Promote);
	TestTrue(TEXT("강 중 강: 처음부터 다시 날림"), ResolveRehit(strong, EStaggerResult::ESR_Strong) == EInterruptHitAction::EIHA_Relaunch);
	TestTrue(TEXT("강 중 약: HP만 감소"), ResolveRehit(strong, EStaggerResult::ESR_Weak) == EInterruptHitAction::EIHA_HpOnly);

	/* 경직 중 버팀, 경직 없음 */
	TestTrue(TEXT("약 중 버팀: 변화 없음"), ResolveRehit(weak, EStaggerResult::ESR_Endure) == EInterruptHitAction::EIHA_None);
	TestTrue(TEXT("강 중 예고 0.50 미만: 변화 없음"), ResolveRehit(strong, EStaggerResult::ESR_ShortWindup) == EInterruptHitAction::EIHA_None);

	/* 경직 결정 */
	TestTrue(TEXT("약한 결정: 약한 경직"), EnemyInterrupt::ToInterrupt(EStaggerResult::ESR_Weak) == weak);
	TestTrue(TEXT("강한 결정: 강한 경직"), EnemyInterrupt::ToInterrupt(EStaggerResult::ESR_Strong) == strong);
	TestTrue(TEXT("버팀: 없음"), EnemyInterrupt::ToInterrupt(EStaggerResult::ESR_Endure) == none);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS