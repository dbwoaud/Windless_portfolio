#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Items/StackRules.h"

using namespace WindlessStack;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStackAcquireTest, "Windless.Inventory.Stack.Acquire",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FStackAcquireTest::RunTest(const FString& Parameters)
{
	/* 기존 스택을 앞에서부터 채우고 남으면 새 스택 */
	{
		const FAcquirePlan plan = PlanAcquire(6, MAX_int32, 5, true, { 3, 5, 4 });
		TestEqual(TEXT("받을 수량"), plan.accepted, 6);
		TestFalse(TEXT("한도 초과 아님"), plan.bClampedByCarryLimit);
		TestTrue(TEXT("기존 스택 추가량 2, 0, 1"), plan.fillAmounts == TArray<int32>({ 2, 0, 1 }));
		TestTrue(TEXT("새 스택 3"), plan.newStacks == TArray<int32>({ 3 }));
	}

	/* 기존 스택만으로 충분 */
	{
		const FAcquirePlan plan = PlanAcquire(2, MAX_int32, 10, true, { 8 });
		TestTrue(TEXT("기존 스택에 2 추가"), plan.fillAmounts == TArray<int32>({ 2 }));
		TestEqual(TEXT("새 스택 없음"), plan.newStacks.Num(), 0);
	}

	/* 기존 스택 없이 최대 중첩으로 나누기 */
	{
		const FAcquirePlan plan = PlanAcquire(12, MAX_int32, 5, true, {});
		TestTrue(TEXT("새 스택 5, 5, 2"), plan.newStacks == TArray<int32>({ 5, 5, 2 }));
	}

	/* 중첩 불가 아이템은 1개씩, 기존 스택 무시 */
	{
		const FAcquirePlan plan = PlanAcquire(3, MAX_int32, 1, false, { 1 });
		TestEqual(TEXT("기존 스택 채우기 없음"), plan.fillAmounts.Num(), 0);
		TestTrue(TEXT("새 스택 1, 1, 1"), plan.newStacks == TArray<int32>({ 1, 1, 1 }));
	}

	/* 소지 한도 */
	{
		const FAcquirePlan plan = PlanAcquire(5, 2, 10, true, {});
		TestEqual(TEXT("한도만큼만 받음"), plan.accepted, 2);
		TestTrue(TEXT("한도 초과 표시"), plan.bClampedByCarryLimit);
		TestTrue(TEXT("새 스택 2"), plan.newStacks == TArray<int32>({ 2 }));
	}
	{
		const FAcquirePlan plan = PlanAcquire(3, 0, 10, true, { 4 });
		TestEqual(TEXT("한도 도달 시 0"), plan.accepted, 0);
		TestTrue(TEXT("한도 도달 표시"), plan.bClampedByCarryLimit);
		TestEqual(TEXT("새 스택 없음"), plan.newStacks.Num(), 0);
		TestTrue(TEXT("기존 스택 추가 없음"), plan.fillAmounts == TArray<int32>({ 0 }));
	}

	/* 경계값 */
	{
		const FAcquirePlan plan = PlanAcquire(0, MAX_int32, 5, true, {});
		TestEqual(TEXT("요청 0은 1로 취급"), plan.accepted, 1);
	}
	{
		const FAcquirePlan plan = PlanAcquire(2, MAX_int32, 0, true, {});
		TestTrue(TEXT("maxStack 0이면 1씩 나눔"), plan.newStacks == TArray<int32>({ 1, 1 }));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStackCarryLimitTest, "Windless.Inventory.Stack.CarryLimit",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FStackCarryLimitTest::RunTest(const FString& Parameters)
{
	/* 한도 결정 */
	TestEqual(TEXT("데이터 한도가 있으면 그 값"), ResolveCarryLimit(3, false, 5), 3);
	TestEqual(TEXT("부상 치유여도 데이터 한도 우선"), ResolveCarryLimit(2, true, 5), 2);
	TestEqual(TEXT("부상 치유는 기본 한도"), ResolveCarryLimit(0, true, 5), 5);
	TestEqual(TEXT("기본 한도 음수는 0"), ResolveCarryLimit(0, true, -1), 0);
	TestEqual(TEXT("일반 아이템은 제한 없음"), ResolveCarryLimit(0, false, 5), 0);

	/* 남은 여유 */
	TestEqual(TEXT("제한 없음은 MAX"), RemainingCarrySpace(0, 10), MAX_int32);
	TestEqual(TEXT("5개 한도에 3개 보유: 2"), RemainingCarrySpace(5, 3), 2);
	TestEqual(TEXT("한도 초과 보유: 0"), RemainingCarrySpace(5, 7), 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStackSplitTest, "Windless.Inventory.Stack.Split",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FStackSplitTest::RunTest(const FString& Parameters)
{
	/* 나누기 */
	TestTrue(TEXT("5개 중 2개 나누기 가능"), CanSplit(5, 2, true));
	TestTrue(TEXT("2개 중 1개 나누기 가능"), CanSplit(2, 1, true));
	TestFalse(TEXT("전부 나누기 불가"), CanSplit(5, 5, true));
	TestFalse(TEXT("0개 나누기 불가"), CanSplit(5, 0, true));
	TestFalse(TEXT("1개짜리는 나누기 불가"), CanSplit(1, 1, true));
	TestFalse(TEXT("중첩 불가 아이템은 나누기 불가"), CanSplit(5, 2, false));

	/* 퀵슬롯 최대 장착 수량 */
	TestEqual(TEXT("데이터 지정값 우선"), ResolveMaxEquipCount(3, 10, true), 3);
	TestEqual(TEXT("미지정이면 최대 중첩"), ResolveMaxEquipCount(0, 10, true), 10);
	TestEqual(TEXT("최대 중첩 0이면 1"), ResolveMaxEquipCount(0, 0, true), 1);
	TestEqual(TEXT("중첩 불가는 1"), ResolveMaxEquipCount(0, 10, false), 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStackAcquirableTest, "Windless.Inventory.Stack.Acquirable",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FStackAcquirableTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("기존 스택 2 + 새 스택 5x2"), AcquirableCount(MAX_int32, 5, true, { 3, 5 }, 2), 12);
	TestEqual(TEXT("소지 한도만큼만"), AcquirableCount(3, 5, true, { 3, 5 }, 2), 3);
	TestEqual(TEXT("소지 한도 도달"), AcquirableCount(0, 5, true, {}, 2), 0);
	TestEqual(TEXT("중첩 불가는 빈자리만큼"), AcquirableCount(MAX_int32, 1, false, { 1 }, 4), 4);
	TestEqual(TEXT("빈자리 없음"), AcquirableCount(MAX_int32, 10, true, {}, 0), 0);

	/* 실제 획득 계획과 일치 */
	const FAcquirePlan fits = PlanAcquire(12, MAX_int32, 5, true, { 3, 5 });
	const FAcquirePlan exceeds = PlanAcquire(13, MAX_int32, 5, true, { 3, 5 });
	TestEqual(TEXT("12개는 새 스택 2개로 충분"), fits.newStacks.Num(), 2);
	TestEqual(TEXT("13개는 새 스택 3개가 필요"), exceeds.newStacks.Num(), 3);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStackQuickSlotTest, "Windless.Inventory.Stack.QuickSlotEquip",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FStackQuickSlotTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("한도보다 적으면 전량"), QuickSlotEquipCount(2, 5, false), 2);
	TestEqual(TEXT("한도보다 많으면 한도까지"), QuickSlotEquipCount(8, 5, false), 5);
	TestEqual(TEXT("한도 0이면 장착 안 함"), QuickSlotEquipCount(3, 0, false), 0);
	TestEqual(TEXT("퀵슬롯끼리는 전량 이동"), QuickSlotEquipCount(8, 5, true), 8);
	return true;
}


#endif // WITH_DEV_AUTOMATION_TESTS