#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Level/SoulMarkerSubsystem.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSoulMarkerEmptyDeathTest, "Windless.Level.SoulMarker.EmptyDeath",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FSoulMarkerEmptyDeathTest::RunTest(const FString& Parameters)
{
	const FVector firstDeath(100.f, 0.f, 0.f);
	const FVector secondDeath(900.f, 0.f, 0.f);
	USoulMarkerSubsystem* markers = NewObject<USoulMarkerSubsystem>();

	/* 탈피석 0개로 처음 사망 */
	markers->CreateMarker(firstDeath, 0);
	TestFalse(TEXT("0개면 지점을 만들지 않음"), markers->HasMarker());

	/* 탈피석 50개를 잃은 뒤 0개로 재사망 */
	markers->CreateMarker(firstDeath, 50);
	markers->CreateMarker(secondDeath, 0);
	TestTrue(TEXT("이전 지점 유지"), markers->HasMarker());
	TestEqual(TEXT("이전 탈피석 유지"), markers->GetRecord().moltStones, 50);
	TestTrue(TEXT("이전 위치 유지"), markers->GetRecord().location.Equals(firstDeath));

	/* 탈피석 1개 이상이면 새 지점으로 교체 */
	markers->CreateMarker(secondDeath, 20);
	TestEqual(TEXT("새 탈피석으로 교체"), markers->GetRecord().moltStones, 20);
	TestTrue(TEXT("새 위치로 교체"), markers->GetRecord().location.Equals(secondDeath));

	/* 이전 버전에서 저장된 0개짜리 지점 */
	FSoulMarkerRecord emptyRecord;
	emptyRecord.bValid = true;
	markers->ApplyRecord(emptyRecord);
	TestFalse(TEXT("0개짜리 저장 기록은 무시"), markers->HasMarker());
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS