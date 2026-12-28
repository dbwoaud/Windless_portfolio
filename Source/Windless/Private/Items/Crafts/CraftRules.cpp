#include "Items/Crafts/CraftRules.h"

int32 WindlessCraft::GetMaterialLimit(const TArray<FCraftIngredient>& ingredients, TFunctionRef<int32(FName)> getOwnedCount)
{
	if (ingredients.IsEmpty())
		return 0;

	/* 같은 재료가 여러 줄이면 합산 */
	TMap<FName, int32> required;
	for (const FCraftIngredient& ingredient : ingredients)
	{
		if (ingredient.itemId.IsNone() || ingredient.quantity <= 0)
			return 0;

		required.FindOrAdd(ingredient.itemId) += ingredient.quantity;
	}

	int32 limit = MAX_int32;
	for (const TPair<FName, int32>& pair : required)
		limit = FMath::Min(limit, getOwnedCount(pair.Key) / pair.Value);

	return FMath::Max(0, limit);
}