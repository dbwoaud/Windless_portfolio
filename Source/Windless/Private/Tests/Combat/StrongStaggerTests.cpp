#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Characters/StrongStagger.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStrongStaggerPhaseTest, "Windless.Combat.StrongStagger.Phase",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FStrongStaggerPhaseTest::RunTest(const FString& Parameters)
{
	const FStrongStaggerTimes times;

	TestEqual(TEXT("전체 2.3초"), times.GetTotal(), 2.3f, 0.001f);
	TestTrue(TEXT("0.00: 날아감"), StrongStagger::GetPhase(times, 0.f) == EStrongStaggerPhase::ESSP_Launch);
	TestTrue(TEXT("0.49: 날아감"), StrongStagger::GetPhase(times, 0.49f) == EStrongStaggerPhase::ESSP_Launch);
	TestTrue(TEXT("0.50: 다운"), StrongStagger::GetPhase(times, 0.50f) == EStrongStaggerPhase::ESSP_Down);
	TestTrue(TEXT("1.49: 다운"), StrongStagger::GetPhase(times, 1.49f) == EStrongStaggerPhase::ESSP_Down);
	TestTrue(TEXT("1.50: 기상"), StrongStagger::GetPhase(times, 1.50f) == EStrongStaggerPhase::ESSP_GetUp);
	TestTrue(TEXT("2.30: 끝"), StrongStagger::GetPhase(times, 2.30f) == EStrongStaggerPhase::ESSP_Done);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStrongStaggerLaunchVelocityTest, "Windless.Combat.StrongStagger.LaunchVelocity",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FStrongStaggerLaunchVelocityTest::RunTest(const FString& Parameters)
{
	const float gravityZ = -980.f;
	const FVector velocity = StrongStagger::ComputeLaunchVelocity(FVector(1.f, 0.f, 0.f), 300.f, 0.5f, gravityZ);
	TestEqual(TEXT("수평 속도 600cm/s"), velocity.X, 600.0, 0.01);
	TestEqual(TEXT("옆으로 새지 않음"), velocity.Y, 0.0, 0.01);
	TestEqual(TEXT("수직 속도 245cm/s"), velocity.Z, 245.0, 0.01);

	const float t = 0.5f;
	TestEqual(TEXT("0.5초 뒤 수평 거리 3m"), velocity.X * t, 300.0, 0.01);
	TestEqual(TEXT("0.5초 뒤 같은 높이로 착지"), velocity.Z * t + 0.5f * gravityZ * t * t, 0.0, 0.01);

	const FVector diagonal = StrongStagger::ComputeLaunchVelocity(FVector(0.f, 1.f, 1.f), 300.f, 0.5f, gravityZ);
	TestEqual(TEXT("대각선 입력도 수평 600cm/s"), FVector(diagonal.X, diagonal.Y, 0.f).Size(), 600.0, 0.01);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStrongStaggerLaunchDirectionTest, "Windless.Combat.StrongStagger.LaunchDirection",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FStrongStaggerLaunchDirectionTest::RunTest(const FString& Parameters)
{
	const FVector forward(1.f, 0.f, 0.f);

	const FVector away = StrongStagger::ComputeLaunchDirection(FVector(100.f, 0.f, 0.f), FVector(0.f, 0.f, 50.f), forward);
	TestTrue(TEXT("공격 반대쪽 수평 방향"), away.Equals(FVector(1.f, 0.f, 0.f), 0.001f));

	const FVector fallback = StrongStagger::ComputeLaunchDirection(FVector::ZeroVector, FVector(0.f, 0.f, 50.f), forward);
	TestTrue(TEXT("위치가 겹치면 뒤쪽"), fallback.Equals(FVector(-1.f, 0.f, 0.f), 0.001f));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS