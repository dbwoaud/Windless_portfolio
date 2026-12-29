#include "Items/Effects/ConsumableEffects.h"
#include "Components/AttributeComponent.h"
#include "Components/BodyPartComponent.h"
#include "Components/RepairComponent.h"
#include "Level/ChaosZoneVolume.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"

bool FHealHPEffect::Apply(const FItemEffectContext& context)
{
	if (context.bodyParts)
	{
		const EBodyPart part = (context.targetPart != EBodyPart::EBP_None)
			? context.targetPart
			: context.bodyParts->GetLowestHealthPart();

		return part != EBodyPart::EBP_None && context.bodyParts->HealPart(part, context.data.effectAmount);
	}

	if (context.attributes)
	{
		context.attributes->Heal(context.data.effectAmount);
		return true;
	}
	return false;
}

bool FHealHPEffect::CanApplyToPart(const FPartStatus& status) const
{
	return !status.bDisabled && status.health < status.maxHealth;
}

bool FCureInjuryEffect::Apply(const FItemEffectContext& context)
{
	if (!context.bodyParts || context.targetPart == EBodyPart::EBP_None)
		return false;

	return context.bodyParts->CurePartInjury(context.targetPart, context.data.targetInjury);
}

bool FCureInjuryEffect::CanApplyToPart(const FPartStatus& status) const
{
	return status.bHasItemInjury;
}

bool FRevivePartEffect::Apply(const FItemEffectContext& context)
{
	if (!context.bodyParts || context.targetPart == EBodyPart::EBP_None)
		return false;

	if (!context.bodyParts->IsInSaveZone())
		return false;

	return context.bodyParts->RevivePart(context.targetPart, reviveHealthRatio);
}

bool FRevivePartEffect::CanApplyToPart(const FPartStatus& status) const
{
	return status.bDisabled;
}

bool FRecoverChaosEffect::Apply(const FItemEffectContext& context)
{
	if (!context.attributes)
		return false;

	context.attributes->RecoverChaos(context.data.effectAmount);
	return true;
}

bool FBodyHeatEffect::Apply(const FItemEffectContext& context)
{
	if (!context.attributes)
		return false;

	context.attributes->ApplyTimedBodyHeat(context.data.effectAmount, context.data.effectDuration);
	return true;
}

bool FGiveMoneyEffect::Apply(const FItemEffectContext& context)
{
	const int32 amount = FMath::RoundToInt(context.data.effectAmount);
	if (!context.attributes || amount <= 0)
		return false;

	context.attributes->AddMoltStones(amount);
	return true;
}

bool FRepairToolEffect::Apply(const FItemEffectContext& context)
{
	URepairComponent* repair = context.owner ? context.owner->FindComponentByClass<URepairComponent>() : nullptr;
	if (!repair || context.instanceUID == 0)
		return false;

	const int64 targetUID = FindMostWornTarget(repair->GetRepairTargets());
	return targetUID != 0 && repair->RepairWithTool(context.instanceUID, targetUID);
}

int64 FRepairToolEffect::FindMostWornTarget(const TArray<FRepairTargetEntry>& targets)
{
	int64 worstUID = 0;
	float worstRatio = 1.f;

	for (const FRepairTargetEntry& target : targets)
	{
		if (target.requiredCharge <= 0.f || target.maxDurability <= 0.f)
			continue;

		const float ratio = target.GetDurabilityPercent();
		if (ratio < worstRatio)
		{
			worstRatio = ratio;
			worstUID = target.instanceUID;
		}
	}
	return worstUID;
}

bool FSpawnLightStoneEffect::Apply(const FItemEffectContext& context)
{
	UWorld* world = context.owner ? context.owner->GetWorld() : nullptr;
	AChaosZoneVolume* stone = world
		? world->SpawnActor<AChaosZoneVolume>(context.owner->GetActorLocation(), FRotator::ZeroRotator)
		: nullptr;
	if (!stone)
		return false;

	if (placedStone.IsValid())
		placedStone->Destroy();

	stone->InitAsLight(0.f, lightRadius);
	stone->SetLifeSpan(context.data.effectDuration > 0.f ? context.data.effectDuration : defaultLifeSpan);
	placedStone = stone;
	return true;
}