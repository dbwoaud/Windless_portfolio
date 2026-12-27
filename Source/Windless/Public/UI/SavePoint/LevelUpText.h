#pragma once

#include "CoreMinimal.h"

namespace WindlessLevelUpText
{
	/* 탈피 전 현재 스탯 */
	struct FLevelUpSource
	{
		float headHealth = 0.f; // 머리 최대 체력
		float chestHealth = 0.f; // 가슴 최대 체력
		float leftArmHealth = 0.f; // 왼팔 최대 체력
		float rightArmHealth = 0.f; // 오른팔 최대 체력
		float leftLegHealth = 0.f; // 왼다리 최대 체력
		float rightLegHealth = 0.f; // 오른다리 최대 체력
		float stamina = 0.f; // 최대 스태미나
		float attackPower = 0.f; // 기본 공격력
		float willPower = 0.f; // 정신력
	};


	/* 표시 내용 */
	WINDLESS_API TArray<FString> MakeStatLines(const FLevelUpSource& source); // 스탯 변화를 줄 단위로 만드는 함수
	WINDLESS_API FString MakeInventoryLine(int32 level); // 다음 레벨의 소지품 칸 확장 문구를 만드는 함수
}