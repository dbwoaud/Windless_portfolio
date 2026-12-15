#pragma once

#include "CoreMinimal.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "Items/Effects/ItemEffect.h"
#include "Items/Repairs/RepairTypes.h"

class AActor;

/* 체력 회복 효과 */
class FHealHPEffect final : public FItemEffect
{
public:
	virtual bool Apply(const FItemEffectContext& context) override;
	virtual bool TargetsBodyPart() const override { return true; }
	virtual bool CanApplyToPart(const FPartStatus& status) const override;
	virtual bool PrefersMostDamagedPart() const override { return true; }
};

/* 부상 치료 효과 */
class FCureInjuryEffect final : public FItemEffect
{
public:
	virtual bool Apply(const FItemEffectContext& context) override;
	virtual bool TargetsBodyPart() const override { return true; }
	virtual bool CanApplyToPart(const FPartStatus& status) const override;
};

/* 부위 부활 효과 */
class FRevivePartEffect final : public FItemEffect
{
public:
	virtual bool Apply(const FItemEffectContext& context) override;
	virtual bool TargetsBodyPart() const override { return true; }
	virtual bool CanApplyToPart(const FPartStatus& status) const override;

private:
	float reviveHealthRatio = 0.5f; // 부활 시 체력 회복 비율
};

/* 혼돈 회복 효과 */
class FRecoverChaosEffect final : public FItemEffect
{
public:
	virtual bool Apply(const FItemEffectContext& context) override;
};

/* 체온 상승 효과 */
class FBodyHeatEffect final : public FItemEffect
{
public:
	virtual bool Apply(const FItemEffectContext& context) override;
};

/* 재화 지급 효과 */
class FGiveMoneyEffect final : public FItemEffect
{
public:
	virtual bool Apply(const FItemEffectContext& context) override;
};

/* 수리 도구 효과 */
class FRepairToolEffect final : public FItemEffect
{
public:
	virtual bool Apply(const FItemEffectContext& context) override;

	static int64 FindMostWornTarget(const TArray<FRepairTargetEntry>& targets); // 내구도 비율이 가장 낮은 수리 대상을 찾는 함수
};

/* 빛나는 돌 소환 효과 */
class FSpawnLightStoneEffect final : public FItemEffect
{
public:
	virtual bool Apply(const FItemEffectContext& context) override;

private:
	TWeakObjectPtr<AActor> placedStone; // 배치된 빛나는 돌 액터
	float lightRadius = 300.f; // 빛 반경
	float defaultLifeSpan = 60.f; // 유지 시간
};