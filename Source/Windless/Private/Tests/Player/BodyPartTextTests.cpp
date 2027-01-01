#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Characters/BodyPartText.h"
#include "Items/EquipSlotRules.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBodyPartNameTest, "Windless.Player.BodyPart.Name",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FBodyPartNameTest::RunTest(const FString& Parameters)
{
	using WindlessBodyPart::GetDisplayName;

	TestEqual(TEXT("머리"), GetDisplayName(EBodyPart::EBP_Head).ToString(), FString(TEXT("머리")));
	TestEqual(TEXT("가슴"), GetDisplayName(EBodyPart::EBP_Chest).ToString(), FString(TEXT("가슴")));
	TestEqual(TEXT("왼팔"), GetDisplayName(EBodyPart::EBP_LeftArm).ToString(), FString(TEXT("왼팔")));
	TestEqual(TEXT("오른팔"), GetDisplayName(EBodyPart::EBP_RightArm).ToString(), FString(TEXT("오른팔")));
	TestEqual(TEXT("왼다리"), GetDisplayName(EBodyPart::EBP_LeftLeg).ToString(), FString(TEXT("왼다리")));
	TestEqual(TEXT("오른다리"), GetDisplayName(EBodyPart::EBP_RightLeg).ToString(), FString(TEXT("오른다리")));
	TestEqual(TEXT("부위 없음"), GetDisplayName(EBodyPart::EBP_None).ToString(), FString(TEXT("-")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEquipSlotNameTest, "Windless.Inventory.EquipRule.SlotName",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEquipSlotNameTest::RunTest(const FString& Parameters)
{
	using WindlessEquip::GetSlotName;

	TestEqual(TEXT("왼손 슬롯"), GetSlotName(EEquipSlot::EES_LeftHand).ToString(), FString(TEXT("왼손")));
	TestEqual(TEXT("오른손 슬롯"), GetSlotName(EEquipSlot::EES_RightHand).ToString(), FString(TEXT("오른손")));
	TestEqual(TEXT("방어구 슬롯은 부위 이름"), GetSlotName(EEquipSlot::EES_LeftLeg).ToString(), FString(TEXT("왼다리")));
	TestEqual(TEXT("빈 슬롯"), GetSlotName(EEquipSlot::EES_None).ToString(), FString(TEXT("-")));
	return true;
}

#endif