#include "Items/StackRules.h"

WindlessStack::FAcquirePlan WindlessStack::PlanAcquire(int32 requested, int32 carrySpace, int32 maxStack, bool bStackable,
	const TArray<int32>& existingCounts)
{
	FAcquirePlan plan;

	const int32 wanted = FMath::Max(1, requested);
	plan.accepted = FMath::Max(0, FMath::Min(wanted, carrySpace));
	plan.bClampedByCarryLimit = (plan.accepted < wanted);

	const int32 stackLimit = FMath::Max(1, maxStack);
	int32 remaining = plan.accepted;

	/* 기존 스택 채우기 */
	if (bStackable)
	{
		plan.fillAmounts.Init(0, existingCounts.Num());
		for (int32 i = 0; i < existingCounts.Num() && remaining > 0; ++i)
		{
			const int32 moved = FMath::Min(StackSpace(existingCounts[i], stackLimit), remaining);
			plan.fillAmounts[i] = moved;
			remaining -= moved;
		}
	}

	/* 남은 수량을 새 스택으로 나누기 */
	while (remaining > 0)
	{
		const int32 stackSize = bStackable ? FMath::Min(stackLimit, remaining) : 1;
		plan.newStacks.Add(stackSize);
		remaining -= stackSize;
	}

	return plan;
}

int32 WindlessStack::AcquirableCount(int32 carrySpace, int32 maxStack, bool bStackable, const TArray<int32>& existingCounts, int32 newStackSlots)
{
	const int32 stackLimit = FMath::Max(1, maxStack);
	int64 room = static_cast<int64>(newStackSlots) * (bStackable ? stackLimit : 1);

	if (bStackable)
	{
		for (const int32 count : existingCounts)
			room += StackSpace(count, stackLimit);
	}

	return static_cast<int32>(FMath::Clamp<int64>(room, 0, FMath::Max(0, carrySpace)));
}

int32 WindlessStack::ResolveCarryLimit(int32 dataCarryLimit, bool bInjuryCure, int32 defaultInjuryCureLimit)
{
	if (dataCarryLimit > 0)
		return dataCarryLimit;

	if (bInjuryCure)
		return FMath::Max(0, defaultInjuryCureLimit);

	return 0;
}

int32 WindlessStack::RemainingCarrySpace(int32 carryLimit, int32 currentCount)
{
	if (carryLimit <= 0)
		return MAX_int32;

	return FMath::Max(0, carryLimit - currentCount);
}

int32 WindlessStack::StackSpace(int32 currentCount, int32 maxStack)
{
	return FMath::Max(0, maxStack - currentCount);
}

bool WindlessStack::CanSplit(int32 currentCount, int32 splitAmount, bool bStackable)
{
	return bStackable && splitAmount >= 1 && splitAmount < currentCount;
}

int32 WindlessStack::ResolveMaxEquipCount(int32 dataMaxEquipCount, int32 maxStack, bool bStackable)
{
	if (dataMaxEquipCount > 0)
		return dataMaxEquipCount;

	return bStackable ? FMath::Max(1, maxStack) : 1;
}

int32 WindlessStack::QuickSlotEquipCount(int32 sourceCount, int32 maxEquip, bool bFromQuickSlot)
{
	if (bFromQuickSlot) // 퀵슬롯끼리 옮길 때는 전량 이동
		return sourceCount;

	return FMath::Clamp(sourceCount, 0, maxEquip);
}