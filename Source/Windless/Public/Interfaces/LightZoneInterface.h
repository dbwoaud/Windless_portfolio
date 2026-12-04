#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "LightZoneInterface.generated.h"

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class ULightZoneInterface : public UInterface
{
	GENERATED_BODY()
};

// 빛 구역에 반응하는 액터를 정의하는 인터페이스
class WINDLESS_API ILightZoneInterface
{
	GENERATED_BODY()

public:
	virtual void EnterLightZone() = 0; // 빛 구역 진입 시 실행되는 함수
	virtual void ExitLightZone() = 0; // 빛 구역 이탈 시 실행되는 함수
	virtual bool IsInLightZone() const = 0; // 빛 구역 안인지 확인하는 함수
};