#include "Characters/MoveSpeedRules.h"

float MoveSpeedRules::ResolveMaxSpeed(const FMoveSpeedState& state, const FMoveSpeedSettings& settings)
{
	const float baseSpeed = state.bMounted ? settings.mount : state.bCrawling ? settings.crawl : settings.walk;

	if (state.actionState == EActionState::EAS_UsingItem)
		return baseSpeed * FMath::Max(0.f, state.castSpeedRate);

	if (state.bMounted || state.bCrawling)
		return baseSpeed;

	switch (state.actionState)
	{
	case EActionState::EAS_Blocking:
		return settings.guard;

	case EActionState::EAS_Aiming:
		return settings.aim;

	default:
		return state.bSprinting ? settings.sprint : settings.walk;
	}
}