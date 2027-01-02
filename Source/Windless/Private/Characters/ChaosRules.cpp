#include "Characters/ChaosRules.h"
#include "Components/AttributeComponent.h"

EChaosZone WindlessChaos::ResolveZone(const TArray<FChaosZoneEntry>& entries, float& outLimit)
{
	TOptional<float> lightFloor;
	TOptional<float> darkCap;
	for (const FChaosZoneEntry& entry : entries)
	{
		if (entry.zone == EChaosZone::Light)
			lightFloor = FMath::Min(lightFloor.Get(entry.limit), entry.limit);
		else if (entry.zone == EChaosZone::Dark)
			darkCap = FMath::Max(darkCap.Get(entry.limit), entry.limit);
	}

	outLimit = lightFloor.IsSet() ? lightFloor.GetValue() : darkCap.Get(0.f);
	if (lightFloor.IsSet())
		return EChaosZone::Light;

	return darkCap.IsSet() ? EChaosZone::Dark : EChaosZone::Shade;
}

float WindlessChaos::GetVignetteStrength(EChaosState state)
{
	switch (state)
	{
	case EChaosState::ECS_Collapse2: return 0.75f;
	case EChaosState::ECS_Collapse3: return 1.f;
	default:                         return 0.f;
	}
}