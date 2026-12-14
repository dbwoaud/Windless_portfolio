#pragma once

#include "CoreMinimal.h"
#include "Items/ItemTypes.h"

class AActor;
class UAttributeComponent;
class UBodyPartComponent;

struct FItemEffectContext
{
	const FItemData& data; // 사용한 아이템 데이터
	EBodyPart targetPart = EBodyPart::EBP_None; // 아이템 지정 부위
	int64 instanceUID = 0; // 사용한 인스턴스 UID
	AActor* owner = nullptr; // 아이템을 사용한 액터
	UAttributeComponent* attributes = nullptr; // 사용자 속성 컴포넌트
	UBodyPartComponent* bodyParts = nullptr; // 사용자 부위 컴포넌트
};

class WINDLESS_API FItemEffect
{
public:
	virtual ~FItemEffect() = default;

	virtual bool Apply(const FItemEffectContext& context) = 0; // 아이템 효과를 적용하는 함수ㄴ
};