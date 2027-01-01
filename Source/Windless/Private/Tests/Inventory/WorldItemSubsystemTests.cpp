#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Items/WorldItemSubsystem.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWorldItemRemainingTest, "Windless.Inventory.WorldItem.Remaining",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FWorldItemRemainingTest::RunTest(const FString& Parameters)
{
	const FName key(TEXT("Map.Item"));
	UWorldItemSubsystem* items = NewObject<UWorldItemSubsystem>();
	TestEqual(TEXT("기록이 없으면 배치 수량"), items->GetRemaining(key, 5), 5);

	items->RecordRemaining(key, 2);
	TestEqual(TEXT("일부만 주우면 남은 수량"), items->GetRemaining(key, 5), 2);
	TestEqual(TEXT("배치 수량이 줄었으면 그 이하"), items->GetRemaining(key, 1), 1);

	items->RecordRemaining(key, 0);
	TestEqual(TEXT("모두 주우면 0"), items->GetRemaining(key, 5), 0);
	TestEqual(TEXT("다른 아이템에는 영향 없음"), items->GetRemaining(FName(TEXT("Map.Other")), 3), 3);

	items->RecordRemaining(NAME_None, 0);
	TestEqual(TEXT("키가 없는 아이템은 기록하지 않음"), items->GetRemaining(NAME_None, 4), 4);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWorldItemRecordTest, "Windless.Inventory.WorldItem.Record",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FWorldItemRecordTest::RunTest(const FString& Parameters)
{
	const FName savedKey(TEXT("Map.Saved"));
	const FName unsavedKey(TEXT("Map.Unsaved"));
	UWorldItemSubsystem* items = NewObject<UWorldItemSubsystem>();

	int32 appliedCount = 0;
	items->onRecordApplied.AddLambda([&appliedCount]() { ++appliedCount; });

	/* 저장한 뒤 하나 더 줍고 불러오기 */
	items->RecordRemaining(savedKey, 0);
	FWorldItemProgressRecord record;
	items->CollectRecord(record);
	items->RecordRemaining(unsavedKey, 0);
	TestEqual(TEXT("줍는 것만으로는 알리지 않음"), appliedCount, 0);

	items->ApplyRecord(record);
	TestEqual(TEXT("저장 전에 주운 아이템은 유지"), items->GetRemaining(savedKey, 1), 0);
	TestEqual(TEXT("저장 후에 주운 아이템은 되돌림"), items->GetRemaining(unsavedKey, 1), 1);
	TestEqual(TEXT("불러오면 한 번 알림"), appliedCount, 1);

	items->ResetProgress();
	TestEqual(TEXT("초기화하면 기록 없음"), items->GetRemaining(savedKey, 1), 1);
	TestEqual(TEXT("초기화도 알림"), appliedCount, 2);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTSW