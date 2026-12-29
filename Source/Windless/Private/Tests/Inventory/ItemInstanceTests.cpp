#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Items/ItemTypes.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemInstanceOnGridTest, "Windless.Inventory.ItemInstance.OnGrid",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemInstanceOnGridTest::RunTest(const FString& Parameters)
{
	FItemInstance instance;
	TestTrue(TEXT("기본 상태는 그리드"), instance.IsOnGrid());

	instance.quickSlot = EQuickSlot::EQS_Consume1;
	TestFalse(TEXT("퀵슬롯 등록은 그리드 아님"), instance.IsOnGrid());

	instance.quickSlot = EQuickSlot::EQS_None;
	instance.bIsEquipped = true;
	TestFalse(TEXT("장착 중은 그리드 아님"), instance.IsOnGrid());
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS