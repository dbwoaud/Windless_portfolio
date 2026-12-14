#pragma once

#include "CoreMinimal.h"
#include "Templates/UniquePtr.h"
#include "Items/Effects/ItemEffect.h"

class WINDLESS_API FItemEffectRegistry
{
public:
	FItemEffectRegistry();
	~FItemEffectRegistry();
	FItemEffectRegistry(const FItemEffectRegistry&) = delete;
	FItemEffectRegistry& operator=(const FItemEffectRegistry&) = delete;


	/* 효과 설정 */
	void Register(EItemEffect type, TUniquePtr<FItemEffect> effect); // 아이템 효과를 등록하는 함수
	FItemEffect* Find(EItemEffect type) const; // 효과 객체를 반환하는 함수
	bool Apply(const FItemEffectContext& context); // 아이템의 효과 종류에 맞는 효과를 적용하는 함수

private:
	/* 효과 설정 */
	TMap<EItemEffect, TUniquePtr<FItemEffect>> effects; // 등록된 아이템 효과
};