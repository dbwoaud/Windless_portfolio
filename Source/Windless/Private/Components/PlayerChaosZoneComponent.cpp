#include "Components/PlayerChaosZoneComponent.h"
#include "Characters/ChaosRules.h"
#include "Components/AttributeComponent.h"
#include "GameFramework/Actor.h"
#include "Level/ChaosZoneVolume.h"

UPlayerChaosZoneComponent::UPlayerChaosZoneComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPlayerChaosZoneComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!attributes)
		return;

	float limit = 0.f;
	const EChaosZone zone = GetZone(limit);
	attributes->TickChaos(DeltaTime, zone, limit);
}

void UPlayerChaosZoneComponent::EnterLightZone()
{
	++lightZoneCount;
}

void UPlayerChaosZoneComponent::ExitLightZone()
{
	lightZoneCount = FMath::Max(0, lightZoneCount - 1);
}

void UPlayerChaosZoneComponent::AddZone(const AChaosZoneVolume* zone)
{
	zones.AddUnique(zone);
}

void UPlayerChaosZoneComponent::RemoveZone(const AChaosZoneVolume* zone)
{
	zones.Remove(zone);
}

EChaosZone UPlayerChaosZoneComponent::GetZone(float& outLimit) const
{
	TArray<FChaosZoneEntry> entries;
	if (lightZoneCount > 0)
		entries.Add({ EChaosZone::Light, attributes ? attributes->GetLightZoneChaosFloor() : 0.f });

	for (const TWeakObjectPtr<const AChaosZoneVolume>& zone : zones)
	{
		if (zone.IsValid())
			entries.Add({ zone->GetZone(), zone->GetLimit() });
	}

	return WindlessChaos::ResolveZone(entries, outLimit);
}

bool UPlayerChaosZoneComponent::IsInLightZone() const
{
	float limit = 0.f;
	return GetZone(limit) == EChaosZone::Light;
}

void UPlayerChaosZoneComponent::BeginPlay()
{
	Super::BeginPlay();
	attributes = GetOwner()->FindComponentByClass<UAttributeComponent>();
}