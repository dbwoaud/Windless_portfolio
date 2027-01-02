#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Characters/ChaosRules.h"
#include "Components/AttributeComponent.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FChaosResolveZoneTest, "Windless.Player.Chaos.ResolveZone",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FChaosResolveZoneTest::RunTest(const FString& Parameters)
{
	float limit = 0.f;
	auto Resolve = [&limit](const TArray<FChaosZoneEntry>& entries)
		{
			return WindlessChaos::ResolveZone(entries, limit);
		};

	TestTrue(TEXT("구역이 없으면 그늘"), Resolve({}) == EChaosZone::Shade);
	TestEqual(TEXT("그늘의 한계값"), limit, 0.f);

	TestTrue(TEXT("어둠끼리 겹치면 어둠"), Resolve({ { EChaosZone::Dark, 50.f },{ EChaosZone::Dark, 100.f } }) == EChaosZone::Dark);
	TestEqual(TEXT("가장 높은 상한"), limit, 100.f);

	TestTrue(TEXT("빛끼리 겹치면 빛"), Resolve({ { EChaosZone::Light, 0.f },{ EChaosZone::Light, -21.f } }) == EChaosZone::Light);
	TestEqual(TEXT("가장 낮은 하한"), limit, -21.f);

	TestTrue(TEXT("빛과 어둠이 겹치면 빛"), Resolve({ { EChaosZone::Dark, 100.f },{ EChaosZone::Light, 10.f } }) == EChaosZone::Light);
	TestEqual(TEXT("빛의 하한 사용"), limit, 10.f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FChaosVignetteTest, "Windless.Player.Chaos.Vignette",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FChaosVignetteTest::RunTest(const FString& Parameters)
{
	using WindlessChaos::GetVignetteStrength;

	TestEqual(TEXT("이성 유지"), GetVignetteStrength(EChaosState::ECS_Neutral), 0.f);
	TestEqual(TEXT("각성3"), GetVignetteStrength(EChaosState::ECS_Awakening3), 0.f);
	TestEqual(TEXT("붕괴1"), GetVignetteStrength(EChaosState::ECS_Collapse1), 0.f);
	TestEqual(TEXT("붕괴2"), GetVignetteStrength(EChaosState::ECS_Collapse2), 0.75f);
	TestEqual(TEXT("붕괴3"), GetVignetteStrength(EChaosState::ECS_Collapse3), 1.f);
	return true;
}

#endif