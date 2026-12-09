#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Components/PlayerActionStateComponent.h"

namespace
{
	bool Can(EActionState from, EActionState to)
	{
		return UPlayerActionStateComponent::CanTransition(from, to);
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FActionStateTransitionTest, "Windless.Player.ActionState.Transitions",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FActionStateTransitionTest::RunTest(const FString& Parameters)
{
	using S = EActionState;

	/* 자발적 행동은 빈 상태에서만 시작 */
	TestTrue(TEXT("빈 상태 -> 공격"), Can(S::EAS_Unoccupied, S::EAS_Attacking));
	TestTrue(TEXT("빈 상태 -> 아이템 사용"), Can(S::EAS_Unoccupied, S::EAS_UsingItem));
	TestFalse(TEXT("공격 중 -> 방어 불가"), Can(S::EAS_Attacking, S::EAS_Blocking));
	TestFalse(TEXT("아이템 사용 중 -> 공격 불가"), Can(S::EAS_UsingItem, S::EAS_Attacking));

	/* 회피 */
	TestTrue(TEXT("방어 중 -> 회피"), Can(S::EAS_Blocking, S::EAS_Dodge));
	TestTrue(TEXT("조준 중 -> 회피"), Can(S::EAS_Aiming, S::EAS_Dodge));
	TestFalse(TEXT("공격 중 -> 회피 불가"), Can(S::EAS_Attacking, S::EAS_Dodge));

	/* 끊고 들어가는 상태 */
	TestTrue(TEXT("공격 중 -> 피격"), Can(S::EAS_Attacking, S::EAS_HitReaction));
	TestTrue(TEXT("피격 중 -> 넉다운"), Can(S::EAS_HitReaction, S::EAS_Knockdown));
	TestTrue(TEXT("아이템 사용 중 -> 사망"), Can(S::EAS_UsingItem, S::EAS_Dead));

	/* 사망과 해제 */
	TestFalse(TEXT("사망 -> 피격 불가"), Can(S::EAS_Dead, S::EAS_HitReaction));
	TestFalse(TEXT("사망 -> 빈 상태 불가"), Can(S::EAS_Dead, S::EAS_Unoccupied));
	TestFalse(TEXT("공격 중 -> 빈 상태 불가"), Can(S::EAS_Attacking, S::EAS_Unoccupied));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS