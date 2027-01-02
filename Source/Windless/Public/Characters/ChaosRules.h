#pragma once

#include "CoreMinimal.h"

enum class EChaosState : uint8;
enum class EChaosZone : uint8;

struct FChaosZoneEntry
{
	EChaosZone zone; // 빛 구역인지 어둠 구역인지 여부
	float limit = 0.f; // 빛의 하한 또는 어둠의 상한
};

namespace WindlessChaos
{
	WINDLESS_API EChaosZone ResolveZone(const TArray<FChaosZoneEntry>& entries, float& outLimit); // 현재 구역과 한계값을 정하는 함수
	WINDLESS_API float GetVignetteStrength(EChaosState state); // 혼돈 단계별 시야 가림 강도를 반환하는 함수
}