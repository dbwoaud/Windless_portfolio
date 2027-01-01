#include "Items/EquipSlotRules.h"
#include "Characters/BodyPartText.h"

bool WindlessEquip::IsHandSlot(EEquipSlot slot)
{
	return slot == EEquipSlot::EES_LeftHand || slot == EEquipSlot::EES_RightHand;
}

EEquipSlot WindlessEquip::GetSlotGroup(EEquipSlot slot)
{
	switch (slot)
	{
	case EEquipSlot::EES_LeftArm:
	case EEquipSlot::EES_RightArm:
		return EEquipSlot::EES_RightArm;

	case EEquipSlot::EES_LeftLeg:
	case EEquipSlot::EES_RightLeg:
		return EEquipSlot::EES_RightLeg;

	case EEquipSlot::EES_LeftHand:
	case EEquipSlot::EES_RightHand:
		return EEquipSlot::EES_RightHand;

	default:
		return slot;
	}
}

EEquipSlot WindlessEquip::GetPairedSlot(EEquipSlot slot)
{
	switch (slot)
	{
	case EEquipSlot::EES_LeftArm:   return EEquipSlot::EES_RightArm;
	case EEquipSlot::EES_RightArm:  return EEquipSlot::EES_LeftArm;

	case EEquipSlot::EES_LeftLeg:   return EEquipSlot::EES_RightLeg;
	case EEquipSlot::EES_RightLeg:  return EEquipSlot::EES_LeftLeg;

	case EEquipSlot::EES_LeftHand:  return EEquipSlot::EES_RightHand;
	case EEquipSlot::EES_RightHand: return EEquipSlot::EES_LeftHand;

	default: return EEquipSlot::EES_None;
	}
}

EEquipSlot WindlessEquip::GetLeftSlotOfPair(EEquipSlot slot)
{
	switch (slot)
	{
	case EEquipSlot::EES_LeftArm:
	case EEquipSlot::EES_RightArm:
		return EEquipSlot::EES_LeftArm;

	case EEquipSlot::EES_LeftLeg:
	case EEquipSlot::EES_RightLeg:
		return EEquipSlot::EES_LeftLeg;

	case EEquipSlot::EES_LeftHand:
	case EEquipSlot::EES_RightHand:
		return EEquipSlot::EES_LeftHand;

	default:
		return slot;
	}
}

EBodyPart WindlessEquip::SlotToBodyPart(EEquipSlot slot)
{
	switch (slot)
	{
	case EEquipSlot::EES_Head:     return EBodyPart::EBP_Head;
	case EEquipSlot::EES_Chest:    return EBodyPart::EBP_Chest;
	case EEquipSlot::EES_LeftArm:  return EBodyPart::EBP_LeftArm;
	case EEquipSlot::EES_RightArm: return EBodyPart::EBP_RightArm;
	case EEquipSlot::EES_LeftLeg:  return EBodyPart::EBP_LeftLeg;
	case EEquipSlot::EES_RightLeg: return EBodyPart::EBP_RightLeg;
	default:                       return EBodyPart::EBP_None;
	}
}

FText WindlessEquip::GetSlotName(EEquipSlot slot)
{
	switch (slot)
	{
	case EEquipSlot::EES_LeftHand:  return NSLOCTEXT("WindlessEquip", "LeftHand", "왼손");
	case EEquipSlot::EES_RightHand: return NSLOCTEXT("WindlessEquip", "RightHand", "오른손");
	default:                        return WindlessBodyPart::GetDisplayName(SlotToBodyPart(slot));
	}
}

bool WindlessEquip::IsTwoHanded(EEquipSlot itemSlot, EWeaponType weaponType)
{
	return IsHandSlot(itemSlot) &&
		(weaponType == EWeaponType::EWT_TwoHanded || weaponType == EWeaponType::EWT_Bow);
}

bool WindlessEquip::IsSlotCompatible(EItemCategory category, EEquipSlot itemSlot, EEquipSlot targetSlot)
{
	if (category != EItemCategory::EIC_Equipment)
		return false;

	if (itemSlot == EEquipSlot::EES_None || targetSlot == EEquipSlot::EES_None)
		return false;

	return GetSlotGroup(itemSlot) == GetSlotGroup(targetSlot);
}

EEquipSlot WindlessEquip::ResolveAutoSlot(EEquipSlot itemSlot, TFunctionRef<bool(EEquipSlot)> isSlotEmpty)
{
	if (GetPairedSlot(itemSlot) == EEquipSlot::EES_None)
		return itemSlot;

	const EEquipSlot leftSlot = GetLeftSlotOfPair(itemSlot);
	const EEquipSlot rightSlot = GetPairedSlot(leftSlot);

	if (isSlotEmpty(leftSlot))
		return leftSlot;

	if (isSlotEmpty(rightSlot))
		return rightSlot;

	return leftSlot; // 양쪽 모두 차 있으면 왼쪽을 교체
}

EEquipSlot WindlessEquip::ResolveTargetSlot(EEquipSlot itemSlot, bool bTwoHanded, EEquipSlot requestedSlot, TFunctionRef<bool(EEquipSlot)> isSlotEmpty)
{
	if (bTwoHanded)
		return EEquipSlot::EES_RightHand; // 양손무기는 오른손 슬롯 기준으로 장착

	if (requestedSlot == EEquipSlot::EES_None)
		return ResolveAutoSlot(itemSlot, isSlotEmpty);

	return requestedSlot;
}

EEquipSlot WindlessEquip::FindTwoHandedConflict(EEquipSlot targetSlot, bool bEquippingTwoHanded, EHandOccupant pairedOccupant)
{
	if (!IsHandSlot(targetSlot) || pairedOccupant == EHandOccupant::Empty)
		return EEquipSlot::EES_None;

	if (bEquippingTwoHanded || pairedOccupant == EHandOccupant::TwoHanded)
		return GetPairedSlot(targetSlot);

	return EEquipSlot::EES_None;
}

EEquipSlot WindlessEquip::GetOccupyingSlot(EEquipSlot slot, bool bSlotOccupied, EHandOccupant pairedOccupant)
{
	if (!IsHandSlot(slot) || bSlotOccupied)
		return slot;

	return pairedOccupant == EHandOccupant::TwoHanded ? GetPairedSlot(slot) : slot;
}