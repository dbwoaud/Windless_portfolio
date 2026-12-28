#pragma once

#include "CoreMinimal.h"
#include "Items/Crafts/CraftTypes.h"

namespace WindlessCraft
{
	/* 재료 */
	WINDLESS_API int32 GetMaterialLimit(const TArray<FCraftIngredient>& ingredients, TFunctionRef<int32(FName)> getOwnedCount); // 최대 제작 가능 횟수를 반환하는 함수
}