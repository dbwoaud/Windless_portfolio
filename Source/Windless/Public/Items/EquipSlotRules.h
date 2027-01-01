#pragma once

#include "CoreMinimal.h"
#include "Templates/Function.h"
#include "Items/ItemTypes.h"

namespace WindlessEquip
{
	/* 손 슬롯을 차지한 장비 종류 */
	enum class EHandOccupant : uint8
	{
		Empty, // 비어 있음
		Normal, // 한손무기
		TwoHanded // 양손무기
	};


	/* 슬롯 분류 */
	WINDLESS_API bool IsHandSlot(EEquipSlot slot); // 손 슬롯인지 확인하는 함수
	WINDLESS_API EEquipSlot GetSlotGroup(EEquipSlot slot); // 좌우 짝 그룹의 대표값을 반환하는 함수
	WINDLESS_API EEquipSlot GetPairedSlot(EEquipSlot slot); // 좌우 짝 슬롯을 반환하는 함수
	WINDLESS_API EEquipSlot GetLeftSlotOfPair(EEquipSlot slot); // 좌우 짝의 왼쪽 슬롯을 반환하는 함수
	WINDLESS_API EBodyPart SlotToBodyPart(EEquipSlot slot); // 슬롯과 신체 부위를 연결하는 함수
	WINDLESS_API FText GetSlotName(EEquipSlot slot); // 슬롯 이름을 반환하는 함수


	/* 장착 판정 */
	WINDLESS_API bool IsTwoHanded(EEquipSlot itemSlot, EWeaponType weaponType); // 양손 장비인지 확인하는 함수
	WINDLESS_API bool IsSlotCompatible(EItemCategory category, EEquipSlot itemSlot, EEquipSlot targetSlot); // 아이템을 슬롯에 장착할 수 있는지 확인하는 함수
	WINDLESS_API EEquipSlot ResolveAutoSlot(EEquipSlot itemSlot, TFunctionRef<bool(EEquipSlot)> isSlotEmpty); // 짝 슬롯 중 빈 슬롯을 선택하는 함수
	WINDLESS_API EEquipSlot ResolveTargetSlot(EEquipSlot itemSlot, bool bTwoHanded, EEquipSlot requestedSlot, TFunctionRef<bool(EEquipSlot)> isSlotEmpty); // 장착 슬롯을 결정하는 함수
	WINDLESS_API EEquipSlot FindTwoHandedConflict(EEquipSlot targetSlot, bool bEquippingTwoHanded, EHandOccupant pairedOccupant); // 함께 비워야 하는 반대 손 슬롯을 반환하는 함수
	WINDLESS_API EEquipSlot GetOccupyingSlot(EEquipSlot slot, bool bSlotOccupied, EHandOccupant pairedOccupant); // 칸을 차지한 슬롯을 반환하는 함수
}