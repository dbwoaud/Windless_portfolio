#include "Items/Effects/ItemEffectRegistry.h"
#include "Items/Effects/ConsumableEffects.h"

FItemEffectRegistry::FItemEffectRegistry()
{
	Register(EItemEffect::EIE_HealHP, MakeUnique<FHealHPEffect>());
	Register(EItemEffect::EIE_CureInjury, MakeUnique<FCureInjuryEffect>());
	Register(EItemEffect::EIE_RevivePart, MakeUnique<FRevivePartEffect>());
	Register(EItemEffect::EIE_RecoverChaos, MakeUnique<FRecoverChaosEffect>());
	Register(EItemEffect::EIE_BodyHeat, MakeUnique<FBodyHeatEffect>());
	Register(EItemEffect::EIE_GiveMoney, MakeUnique<FGiveMoneyEffect>());
	Register(EItemEffect::EIE_RepairTool, MakeUnique<FRepairToolEffect>());
	Register(EItemEffect::EIE_SpawnObject, MakeUnique<FSpawnLightStoneEffect>());
}

FItemEffectRegistry::~FItemEffectRegistry() = default;

void FItemEffectRegistry::Register(EItemEffect type, TUniquePtr<FItemEffect> effect)
{
	effects.Add(type, MoveTemp(effect));
}

FItemEffect* FItemEffectRegistry::Find(EItemEffect type) const
{
	const TUniquePtr<FItemEffect>* found = effects.Find(type);
	return found ? found->Get() : nullptr;
}

bool FItemEffectRegistry::Apply(const FItemEffectContext& context)
{
	FItemEffect* effect = Find(context.data.effectType);
	return effect && effect->Apply(context);
}