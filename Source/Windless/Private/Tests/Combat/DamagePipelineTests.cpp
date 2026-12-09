#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Characters/DamagePipeline.h"

namespace
{
	FDamageContext MakeContext(float damage)
	{
		FCombatHitInfo hit;
		hit.damage = damage;
		return FDamageContext(hit);
	}
}

/* 실행 순서와 대미지 전달 */
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDamagePipelineOrderTest, "Windless.Combat.DamagePipeline.Order",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FDamagePipelineOrderTest::RunTest(const FString& Parameters)
{
	TArray<FName> visited;
	FDamagePipeline pipeline;
	pipeline
		.Add(TEXT("Double"), [&visited](FDamageContext& c) { visited.Add(TEXT("Double")); c.damage *= 2.f; return EDamageStepResult::Continue; })
		.Add(TEXT("Plus5"), [&visited](FDamageContext& c) { visited.Add(TEXT("Plus5"));  c.damage += 5.f; return EDamageStepResult::Continue; });

	FDamageContext context = MakeContext(10.f);
	TestTrue(TEXT("모든 단계 통과 시 피격 성립"), pipeline.Run(context));
	TestTrue(TEXT("등록 순서대로 실행"), visited.Num() == 2 && visited[0] == TEXT("Double") && visited[1] == TEXT("Plus5"));
	TestEqual(TEXT("앞 단계의 수정이 다음 단계로 전달"), context.damage, 25.f);
	TestEqual(TEXT("원본 피격 정보는 보존"), context.hit.damage, 10.f);
	TestTrue(TEXT("막은 단계 없음"), context.rejectedBy.IsNone());
	return true;
}

/* 중간 단계에서 무효 */
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDamagePipelineRejectTest, "Windless.Combat.DamagePipeline.Reject",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FDamagePipelineRejectTest::RunTest(const FString& Parameters)
{
	bool bLastStepRan = false;
	FDamagePipeline pipeline;
	pipeline
		.Add(TEXT("Pass"), [](FDamageContext&) { return EDamageStepResult::Continue; })
		.Add(TEXT("Guard"), [](FDamageContext& c) { c.damage = 0.f; return EDamageStepResult::Reject; })
		.Add(TEXT("Body"), [&bLastStepRan](FDamageContext&) { bLastStepRan = true; return EDamageStepResult::Continue; });

	FDamageContext context = MakeContext(30.f);
	TestFalse(TEXT("Reject 시 피격 불성립"), pipeline.Run(context));
	TestFalse(TEXT("Reject 이후 단계는 실행 안 함"), bLastStepRan);
	TestTrue(TEXT("막은 단계 이름 기록"), context.rejectedBy == TEXT("Guard"));
	return true;
}

/* 경계 */
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDamagePipelineEdgeTest, "Windless.Combat.DamagePipeline.Edge",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FDamagePipelineEdgeTest::RunTest(const FString& Parameters)
{
	FDamagePipeline empty;
	FDamageContext context = MakeContext(12.f);
	TestTrue(TEXT("단계가 없으면 피격 성립"), empty.Run(context));
	TestEqual(TEXT("단계가 없으면 대미지 그대로"), context.damage, 12.f);
	TestEqual(TEXT("음수 대미지는 0으로 시작"), MakeContext(-5.f).damage, 0.f);

	FDamagePipeline pipeline;
	pipeline.Add(TEXT("A"), [](FDamageContext&) { return EDamageStepResult::Continue; });
	TestEqual(TEXT("단계 수"), pipeline.Num(), 1);
	pipeline.Reset();
	TestEqual(TEXT("Reset 후 단계 수"), pipeline.Num(), 0);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS