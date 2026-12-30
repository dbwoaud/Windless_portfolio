#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Characters/MoveSpeedRules.h"

namespace
{
	FMoveSpeedSettings MakeSpeedSettings()
	{
		FMoveSpeedSettings settings;
		settings.walk = 240.f;
		settings.sprint = 500.f;
		settings.guard = 200.f;
		settings.aim = 150.f;
		settings.crawl = 100.f;
		settings.mount = 1200.f;
		return settings;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMoveSpeedPriorityTest, "Windless.Player.MoveSpeed.Priority",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FMoveSpeedPriorityTest::RunTest(const FString& Parameters)
{
	const FMoveSpeedSettings settings = MakeSpeedSettings();

	FMoveSpeedState state;
	TestEqual(TEXT("기본은 걷기"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 240.f);

	state.bSprinting = true;
	TestEqual(TEXT("달리기"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 500.f);

	state.actionState = EActionState::EAS_Blocking;
	TestEqual(TEXT("가드는 달리기보다 우선"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 200.f);

	state.actionState = EActionState::EAS_Aiming;
	TestEqual(TEXT("조준은 달리기보다 우선"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 150.f);

	state.bCrawling = true;
	TestEqual(TEXT("기어가기는 조준보다 우선"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 100.f);

	state.bMounted = true;
	TestEqual(TEXT("탑승은 기어가기보다 우선"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 1200.f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMoveSpeedCastRateTest, "Windless.Player.MoveSpeed.CastRate",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FMoveSpeedCastRateTest::RunTest(const FString& Parameters)
{
	const FMoveSpeedSettings settings = MakeSpeedSettings();

	FMoveSpeedState state;
	state.castSpeedRate = 0.5f;
	TestEqual(TEXT("사용 중이 아니면 배율 무시"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 240.f);

	state.actionState = EActionState::EAS_UsingItem;
	state.bSprinting = true;
	TestEqual(TEXT("걷기 속도에 배율 적용"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 120.f);

	state.bCrawling = true;
	TestEqual(TEXT("기어가기 속도에 배율 적용"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 50.f);

	state.bMounted = true;
	TestEqual(TEXT("탑승 속도에 배율 적용"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 600.f);

	state.castSpeedRate = -1.f;
	TestEqual(TEXT("음수 배율은 정지"), MoveSpeedRules::ResolveMaxSpeed(state, settings), 0.f);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS