#pragma once

#include "CoreMinimal.h"

namespace WindlessStack
{
	/* 아이템 획득 계획 */
	struct FAcquirePlan
	{
		int32 accepted = 0; // 소지 한도를 반영한 수량
		bool bClampedByCarryLimit = false; // 소지 한도로 요청보다 적게 받는지 여부
		TArray<int32> fillAmounts; // 기존 스택별로 더할 수량 
		TArray<int32> newStacks; // 새로 만들 스택별 수량
	};


	/* 획득 */
	WINDLESS_API FAcquirePlan PlanAcquire(int32 requested, int32 carrySpace, int32 maxStack, bool bStackable, 
		const TArray<int32>& existingCounts); // 기존 스택과 새 스택에 나눠 아이템을 담는 계획을 만드는 함수
	
	WINDLESS_API int32 AcquirableCount(int32 carrySpace, int32 maxStack, bool bStackable,
		const TArray<int32>& existingCounts, int32 newStackSlots); // 획득 가능한 최대 수량을 반환하는 함수


	/* 소지 한도 */
	WINDLESS_API int32 ResolveCarryLimit(int32 dataCarryLimit, bool bInjuryCure, int32 defaultInjuryCureLimit); // 아이템의 소지 한도를 결정하는 함수
	WINDLESS_API int32 RemainingCarrySpace(int32 carryLimit, int32 currentCount); // 소지 한도까지 남은 수량을 반환하는 함수


	/* 스택 */
	WINDLESS_API int32 StackSpace(int32 currentCount, int32 maxStack); // 스택 여유 수량을 반환하는 함수
	WINDLESS_API bool CanSplit(int32 currentCount, int32 splitAmount, bool bStackable); // 스택을 나눌 수 있는지 확인하는 함수
	WINDLESS_API int32 ResolveMaxEquipCount(int32 dataMaxEquipCount, int32 maxStack, bool bStackable); // 퀵슬롯에 장착할 수 있는 최대 수량을 결정하는 함수
	WINDLESS_API int32 QuickSlotEquipCount(int32 sourceCount, int32 maxEquip, bool bFromQuickSlot); // 퀵슬롯에 장착할 수량을 결정하는 함수
}