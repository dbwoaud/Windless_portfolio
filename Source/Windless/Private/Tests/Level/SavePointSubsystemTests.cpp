#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Level/SavePointSubsystem.h"

namespace
{
	FSavePointRecord MakeSavePointRecord(FName id, int32 order)
	{
		FSavePointRecord record;
		record.savePointId = id;
		record.activationOrder = order;
		return record;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSavePointOrderAfterLoadTest, "Windless.Level.SavePoint.OrderAfterLoad",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FSavePointOrderAfterLoadTest::RunTest(const FString& Parameters)
{
	USavePointSubsystem* savePoints = NewObject<USavePointSubsystem>();

	FSavePointProgressRecord progress;
	progress.activatedSavePoints.Add(MakeSavePointRecord(TEXT("A"), 3));
	progress.activatedSavePoints.Add(MakeSavePointRecord(TEXT("B"), 7));
	savePoints->ApplyRecord(progress);

	FSavePointRecord latest;
	TestTrue(TEXT("로드 직후 최근 지점 있음"), savePoints->FindLatestActivated(latest));
	TestTrue(TEXT("로드 직후 최근 지점은 B"), latest.savePointId == TEXT("B"));

	/* 로드 후 예전 지점에서 휴식 */
	savePoints->TouchActivationOrder(TEXT("A"));
	savePoints->FindLatestActivated(latest);
	TestTrue(TEXT("휴식한 A가 최근 지점"), latest.savePointId == TEXT("A"));
	TestEqual(TEXT("저장된 최대 순번 다음 번호"), latest.activationOrder, 8);

	/* 이미 최근 지점이면 순번 유지 */
	savePoints->TouchActivationOrder(TEXT("A"));
	savePoints->FindLatestActivated(latest);
	TestEqual(TEXT("다시 휴식해도 순번 유지"), latest.activationOrder, 8);

	/* 빈 기록 */
	savePoints->ApplyRecord(FSavePointProgressRecord());
	TestFalse(TEXT("빈 기록이면 최근 지점 없음"), savePoints->FindLatestActivated(latest));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS