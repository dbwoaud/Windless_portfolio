#pragma once

#include "CoreMinimal.h"
#include "WorldItemTypes.generated.h"

USTRUCT()
struct FWorldItemProgressRecord
{
	GENERATED_BODY()

	UPROPERTY(SaveGame)
	TMap<FName, int32> remainingCounts; // 배치 아이템 남은 수량
};