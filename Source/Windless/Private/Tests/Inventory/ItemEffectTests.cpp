#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Items/Effects/ItemEffectRegistry.h"
#include "Components/AttributeComponent.h"
#include "Items/Effects/ConsumableEffects.h"

namespace
{
	class FCountingEffect final : public FItemEffect
	{
	public:
		int32 calls = 0;

		virtual bool Apply(const FItemEffectContext& context) override
		{
			++calls;
			return true;
		}
	};

	FRepairTargetEntry MakeRepairTarget(int64 uid, float current, float max, float charge)
	{
		FRepairTargetEntry entry;
		entry.instanceUID = uid;
		entry.currentDurability = current;
		entry.maxDurability = max;
		entry.requiredCharge = charge;
		return entry;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemEffectRegistryTest, "Windless.Inventory.ItemEffect.Registry",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemEffectRegistryTest::RunTest(const FString& Parameters)
{
	FItemEffectRegistry registry;

	/* 기본 등록 */
	const EItemEffect registered[] = {
		EItemEffect::EIE_HealHP, EItemEffect::EIE_CureInjury, EItemEffect::EIE_RevivePart, EItemEffect::EIE_RecoverChaos,
		EItemEffect::EIE_BodyHeat, EItemEffect::EIE_GiveMoney, EItemEffect::EIE_RepairTool, EItemEffect::EIE_SpawnObject };
	for (const EItemEffect type : registered)
		TestNotNull(*FString::Printf(TEXT("기본 등록 효과 %d"), static_cast<int32>(type)), registry.Find(type));

	TestNull(TEXT("투척은 미구현"), registry.Find(EItemEffect::EIE_Throw));
	TestNull(TEXT("탐지는 미구현"), registry.Find(EItemEffect::EIE_Detect));
	TestNull(TEXT("탄약은 효과 없음"), registry.Find(EItemEffect::EIE_Ammo));
	TestNull(TEXT("None은 효과 없음"), registry.Find(EItemEffect::EIE_None));

	/* 미등록 효과 적용은 실패 */
	FItemData data;
	data.effectType = EItemEffect::EIE_Detect;
	const FItemEffectContext context{ data };
	TestFalse(TEXT("미등록 효과는 실패"), registry.Apply(context));

	/* 새 효과 등록 */
	TUniquePtr<FCountingEffect> counting = MakeUnique<FCountingEffect>();
	FCountingEffect* countingRaw = counting.Get();
	registry.Register(EItemEffect::EIE_Detect, MoveTemp(counting));

	TestTrue(TEXT("새로 등록한 효과 적용 성공"), registry.Apply(context));
	TestEqual(TEXT("새 효과가 한 번 호출됨"), countingRaw->calls, 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemEffectNullSafetyTest, "Windless.Inventory.ItemEffect.NullSafety",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemEffectNullSafetyTest::RunTest(const FString& Parameters)
{
	FItemEffectRegistry registry;
	FItemData data;
	const FItemEffectContext context{ data }; // 소유자/컴포넌트/대상 부위 모두 없음

	auto applyAs = [&](EItemEffect type)
		{
			data.effectType = type;
			return registry.Apply(context);
		};

	TestFalse(TEXT("체력 회복: 컴포넌트 없으면 실패"), applyAs(EItemEffect::EIE_HealHP));
	TestFalse(TEXT("부상 치료: 부위 없으면 실패"), applyAs(EItemEffect::EIE_CureInjury));
	TestFalse(TEXT("부위 부활: 부위 없으면 실패"), applyAs(EItemEffect::EIE_RevivePart));
	TestFalse(TEXT("혼돈 회복: 속성 없으면 실패"), applyAs(EItemEffect::EIE_RecoverChaos));
	TestFalse(TEXT("체온 상승: 속성 없으면 실패"), applyAs(EItemEffect::EIE_BodyHeat));
	TestFalse(TEXT("수리 도구: 소유자 없으면 실패"), applyAs(EItemEffect::EIE_RepairTool));
	TestFalse(TEXT("빛나는 돌: 소유자 없으면 실패"), applyAs(EItemEffect::EIE_SpawnObject));
	TestFalse(TEXT("재화 지급: 속성 없으면 실패"), applyAs(EItemEffect::EIE_GiveMoney));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemEffectRepairTargetTest, "Windless.Inventory.ItemEffect.RepairTarget",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemEffectRepairTargetTest::RunTest(const FString& Parameters)
{
	TArray<FRepairTargetEntry> targets;
	TestEqual(TEXT("대상 없으면 0"), FRepairToolEffect::FindMostWornTarget(targets), (int64)0);

	targets.Add(MakeRepairTarget(1, 80.f, 100.f, 5.f));
	targets.Add(MakeRepairTarget(2, 30.f, 100.f, 10.f));
	targets.Add(MakeRepairTarget(3, 25.f, 50.f, 8.f));
	TestEqual(TEXT("가장 닳은 장비 선택"), FRepairToolEffect::FindMostWornTarget(targets), (int64)2);

	targets.Add(MakeRepairTarget(4, 0.f, 100.f, 0.f));
	targets.Add(MakeRepairTarget(5, 0.f, 0.f, 10.f)); 
	TestEqual(TEXT("수리 불필요, 내구도 없음 제외"), FRepairToolEffect::FindMostWornTarget(targets), (int64)2);

	targets.Add(MakeRepairTarget(6, 15.f, 50.f, 10.f));
	TestEqual(TEXT("동률이면 앞쪽 장비"), FRepairToolEffect::FindMostWornTarget(targets), (int64)2);

	TArray<FRepairTargetEntry> fullTargets;
	fullTargets.Add(MakeRepairTarget(7, 100.f, 100.f, 5.f));
	TestEqual(TEXT("모두 만충이면 0"), FRepairToolEffect::FindMostWornTarget(fullTargets), (int64)0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FItemEffectGiveMoneyTest, "Windless.Inventory.ItemEffect.GiveMoney",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FItemEffectGiveMoneyTest::RunTest(const FString& Parameters)
{
	UAttributeComponent* attributes = NewObject<UAttributeComponent>();
	const int32 before = attributes->GetMoltStones();

	FItemData data;
	data.effectType = EItemEffect::EIE_GiveMoney;
	data.effectAmount = 30.f;

	FItemEffectContext context{ data };
	context.attributes = attributes;

	FGiveMoneyEffect effect;
	TestTrue(TEXT("지급 성공"), effect.Apply(context));
	TestEqual(TEXT("효과량만큼 탈피석 증가"), attributes->GetMoltStones(), before + 30);

	data.effectAmount = 0.f;
	TestFalse(TEXT("효과량이 0이면 실패"), effect.Apply(context));
	TestEqual(TEXT("실패하면 변화 없음"), attributes->GetMoltStones(), before + 30);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS