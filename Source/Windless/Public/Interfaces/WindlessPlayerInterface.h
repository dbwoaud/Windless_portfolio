#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WindlessPlayerInterface.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDeathSignature); // 플레이어 사망 시 호출되는 델리게이트

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UWindlessPlayerInterface : public UInterface
{
	GENERATED_BODY()
};

// 사망 및 부활에 참여하는 플레이어를 정의하는 인터페이스
class WINDLESS_API IWindlessPlayerInterface
{
	GENERATED_BODY()

public:
	virtual bool IsAlive() = 0; // 살아 있는지 확인하는 함수
	virtual void Revive() = 0; // 부활 시 상태를 되돌리는 함수
	virtual bool IsInCombatState() const = 0; // 전투 중인지 확인하는 함수
	virtual FOnPlayerDeathSignature& GetOnPlayerDeath() = 0; // 사망 델리게이트를 반환하는 함수
};