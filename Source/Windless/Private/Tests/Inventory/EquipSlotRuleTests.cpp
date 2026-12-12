#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Items/EquipSlotRules.h"

using namespace WindlessEquip;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEquipRuleSlotPairTest, "Windless.Inventory.EquipRule.SlotPair",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEquipRuleSlotPairTest::RunTest(const FString& Parameters)
{
	/* 좌우 짝 */
	TestEqual(TEXT("왼팔의 짝은 오른팔"), GetPairedSlot(EEquipSlot::EES_LeftArm), EEquipSlot::EES_RightArm);
	TestEqual(TEXT("오른손의 짝은 왼손"), GetPairedSlot(EEquipSlot::EES_RightHand), EEquipSlot::EES_LeftHand);
	TestEqual(TEXT("머리는 짝 없음"), GetPairedSlot(EEquipSlot::EES_Head), EEquipSlot::EES_None);

	/* 그룹과 왼쪽 슬롯 */
	TestEqual(TEXT("좌우 다리는 같은 그룹"), GetSlotGroup(EEquipSlot::EES_LeftLeg), GetSlotGroup(EEquipSlot::EES_RightLeg));
	TestNotEqual(TEXT("팔과 다리는 다른 그룹"), GetSlotGroup(EEquipSlot::EES_LeftArm), GetSlotGroup(EEquipSlot::EES_LeftLeg));
	TestEqual(TEXT("오른손 쌍의 왼쪽은 왼손"), GetLeftSlotOfPair(EEquipSlot::EES_RightHand), EEquipSlot::EES_LeftHand);
	TestEqual(TEXT("짝 없는 슬롯은 자기 자신"), GetLeftSlotOfPair(EEquipSlot::EES_Chest), EEquipSlot::EES_Chest);

	/* 손 슬롯 */
	TestTrue(TEXT("왼손은 손 슬롯"), IsHandSlot(EEquipSlot::EES_LeftHand));
	TestFalse(TEXT("왼팔은 손 슬롯 아님"), IsHandSlot(EEquipSlot::EES_LeftArm));

	/* 슬롯 -> 부위 */
	TestEqual(TEXT("오른다리 -> 오른다리 부위"), SlotToBodyPart(EEquipSlot::EES_RightLeg), EBodyPart::EBP_RightLeg);
	TestEqual(TEXT("손 슬롯은 부위 없음"), SlotToBodyPart(EEquipSlot::EES_RightHand), EBodyPart::EBP_None);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEquipRuleCompatibleTest, "Windless.Inventory.EquipRule.Compatible",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEquipRuleCompatibleTest::RunTest(const FString& Parameters)
{
	const EItemCategory equip = EItemCategory::EIC_Equipment;

	/* 슬롯 호환 */
	TestTrue(TEXT("왼팔 장비를 오른팔에 장착 가능"), IsSlotCompatible(equip, EEquipSlot::EES_LeftArm, EEquipSlot::EES_RightArm));
	TestTrue(TEXT("오른손 무기를 왼손에 장착 가능"), IsSlotCompatible(equip, EEquipSlot::EES_RightHand, EEquipSlot::EES_LeftHand));
	TestFalse(TEXT("팔 장비를 머리에 장착 불가"), IsSlotCompatible(equip, EEquipSlot::EES_LeftArm, EEquipSlot::EES_Head));
	TestFalse(TEXT("소비 아이템은 장착 불가"), IsSlotCompatible(EItemCategory::EIC_Consumable, EEquipSlot::EES_Head, EEquipSlot::EES_Head));
	TestFalse(TEXT("슬롯 없는 장비는 장착 불가"), IsSlotCompatible(equip, EEquipSlot::EES_None, EEquipSlot::EES_Head));
	TestFalse(TEXT("목표 슬롯 None 불가"), IsSlotCompatible(equip, EEquipSlot::EES_Head, EEquipSlot::EES_None));

	/* 양손 판정 */
	TestTrue(TEXT("양손무기는 양손"), IsTwoHanded(EEquipSlot::EES_RightHand, EWeaponType::EWT_TwoHanded));
	TestTrue(TEXT("활은 양손"), IsTwoHanded(EEquipSlot::EES_LeftHand, EWeaponType::EWT_Bow));
	TestFalse(TEXT("한손무기는 양손 아님"), IsTwoHanded(EEquipSlot::EES_RightHand, EWeaponType::EWT_OneHanded));
	TestFalse(TEXT("방패는 양손 아님"), IsTwoHanded(EEquipSlot::EES_LeftHand, EWeaponType::EWT_Shield));
	TestFalse(TEXT("손 장비가 아니면 양손 아님"), IsTwoHanded(EEquipSlot::EES_Chest, EWeaponType::EWT_TwoHanded));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEquipRuleTargetSlotTest, "Windless.Inventory.EquipRule.TargetSlot",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEquipRuleTargetSlotTest::RunTest(const FString& Parameters)
{
	TArray<EEquipSlot> occupied; // 장착 중인 슬롯 목록
	auto isEmpty = [&occupied](EEquipSlot checkSlot) { return !occupied.Contains(checkSlot); };

	/* 자동 장착: 왼쪽 우선 */
	TestEqual(TEXT("양쪽 비면 왼쪽"), ResolveAutoSlot(EEquipSlot::EES_RightArm, isEmpty), EEquipSlot::EES_LeftArm);

	occupied.Add(EEquipSlot::EES_LeftArm);
	TestEqual(TEXT("왼쪽이 차면 오른쪽"), ResolveAutoSlot(EEquipSlot::EES_LeftArm, isEmpty), EEquipSlot::EES_RightArm);

	occupied.Add(EEquipSlot::EES_RightArm);
	TestEqual(TEXT("양쪽 다 차면 왼쪽 교체"), ResolveAutoSlot(EEquipSlot::EES_RightArm, isEmpty), EEquipSlot::EES_LeftArm);
	TestEqual(TEXT("짝 없는 슬롯은 그대로"), ResolveAutoSlot(EEquipSlot::EES_Head, isEmpty), EEquipSlot::EES_Head);

	/* 최종 장착 슬롯 */
	occupied.Reset();
	TestEqual(TEXT("양손무기는 오른손 고정"),
		ResolveTargetSlot(EEquipSlot::EES_LeftHand, true, EEquipSlot::EES_LeftHand, isEmpty), EEquipSlot::EES_RightHand);
	TestEqual(TEXT("지정 슬롯이 있으면 그대로"),
		ResolveTargetSlot(EEquipSlot::EES_RightHand, false, EEquipSlot::EES_RightHand, isEmpty), EEquipSlot::EES_RightHand);
	TestEqual(TEXT("미지정이면 자동"),
		ResolveTargetSlot(EEquipSlot::EES_RightHand, false, EEquipSlot::EES_None, isEmpty), EEquipSlot::EES_LeftHand);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEquipRuleTwoHandedTest, "Windless.Inventory.EquipRule.TwoHanded",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEquipRuleTwoHandedTest::RunTest(const FString& Parameters)
{
	const EEquipSlot left = EEquipSlot::EES_LeftHand;
	const EEquipSlot right = EEquipSlot::EES_RightHand;
	const EEquipSlot none = EEquipSlot::EES_None;

	/* 양손무기 장착 */
	TestEqual(TEXT("양손무기 장착 + 왼손 방패 -> 왼손 비우기"),
		FindTwoHandedConflict(right, true, EHandOccupant::Normal), left);
	TestEqual(TEXT("양손무기 장착 + 왼손 빔 -> 충돌 없음"),
		FindTwoHandedConflict(right, true, EHandOccupant::Empty), none);

	/* 한손 장착 */
	TestEqual(TEXT("한손 장착 + 반대 손 양손무기 -> 양손무기 해제"),
		FindTwoHandedConflict(left, false, EHandOccupant::TwoHanded), right);
	TestEqual(TEXT("한손 장착 + 반대 손 한손 -> 충돌 없음"),
		FindTwoHandedConflict(left, false, EHandOccupant::Normal), none);
	TestEqual(TEXT("손 슬롯이 아니면 충돌 없음"),
		FindTwoHandedConflict(EEquipSlot::EES_LeftArm, true, EHandOccupant::TwoHanded), none);

	/* 칸 점유 표시 */
	TestEqual(TEXT("왼손 빔 + 오른손 양손무기 -> 왼손 칸은 오른손이 차지"),
		GetOccupyingSlot(left, false, EHandOccupant::TwoHanded), right);
	TestEqual(TEXT("왼손 빔 + 오른손 한손 -> 왼손 칸은 비어 있음"),
		GetOccupyingSlot(left, false, EHandOccupant::Normal), left);
	TestEqual(TEXT("자기 칸에 장비가 있으면 자기 자신"),
		GetOccupyingSlot(left, true, EHandOccupant::TwoHanded), left);
	TestEqual(TEXT("손 슬롯이 아니면 자기 자신"),
		GetOccupyingSlot(EEquipSlot::EES_Head, false, EHandOccupant::TwoHanded), EEquipSlot::EES_Head);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS