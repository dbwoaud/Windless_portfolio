#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Enemy/AI/EnemyAttackRules.h"
#include "Animation/AnimMontage.h"
#include "Enemy/AI/EnemyAttackRow.h"
#include "Sound/SoundBase.h"  

using namespace EnemyAttackRules;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyAttackModeTest, "Windless.EnemyAI.Attack.Mode",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyAttackModeTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("데이터 없으면 몽타주 콤보"), ResolveAttackMode(false, false) == EEnemyAttackMode::MontageCombo);
	TestTrue(TEXT("데이터 없으면 선택기가 있어도 몽타주 콤보"), ResolveAttackMode(false, true) == EEnemyAttackMode::MontageCombo);
	TestTrue(TEXT("데이터만 있으면 데이터 공격"), ResolveAttackMode(true, false) == EEnemyAttackMode::DataAttack);
	TestTrue(TEXT("데이터와 선택기 모두 있으면 카드 선택"), ResolveAttackMode(true, true) == EEnemyAttackMode::CardSelection);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyEngageRangeTest, "Windless.EnemyAI.Attack.EngageRange",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyEngageRangeTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("몽타주 콤보는 BP 사거리"), ComputeEngageRange(false, 3.f, 2.f, 150.f), 150.f);
	TestEqual(TEXT("데이터 사거리가 없으면 BP 사거리"), ComputeEngageRange(true, 0.f, 2.f, 150.f), 150.f);
	TestEqual(TEXT("선호 거리가 더 짧으면 선호 거리"), ComputeEngageRange(true, 3.f, 1.8f, 150.f), 180.f);
	TestEqual(TEXT("선호 거리가 더 길면 최대 사거리"), ComputeEngageRange(true, 2.f, 4.f, 150.f), 200.f);
	TestEqual(TEXT("선호 거리 미지정이면 최대 사거리"), ComputeEngageRange(true, 2.5f, 0.f, 150.f), 250.f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyComboHitsTest, "Windless.EnemyAI.Attack.ComboHits",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyComboHitsTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("데이터 공격은 1회"), ResolveComboHits(true, 2, 3, 0.9f), 1);

	TestEqual(TEXT("2~3타: 난수 0이면 2타"), ResolveComboHits(false, 2, 3, 0.f), 2);
	TestEqual(TEXT("2~3타: 난수 0.49면 2타"), ResolveComboHits(false, 2, 3, 0.49f), 2);
	TestEqual(TEXT("2~3타: 난수 0.5면 3타"), ResolveComboHits(false, 2, 3, 0.5f), 3);
	TestEqual(TEXT("2~3타: 난수 1이어도 최대 3타"), ResolveComboHits(false, 2, 3, 1.f), 3);

	TestEqual(TEXT("최소가 최대보다 크면 최대로 고정"), ResolveComboHits(false, 5, 3, 0.f), 3);
	TestEqual(TEXT("최소=최대면 항상 그 값"), ResolveComboHits(false, 2, 2, 0.7f), 2);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyRestTimeTest, "Windless.EnemyAI.Attack.RestTime",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyRestTimeTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("데이터 공격 + 원형 있음 = 원형 쉬는 시간"), ResolveRestTime(true, true, 0.7f, 1.5f), 0.7f);
	TestEqual(TEXT("데이터 공격 + 원형 없음 = BP 후딜"), ResolveRestTime(true, false, 0.7f, 1.5f), 1.5f);
	TestEqual(TEXT("몽타주 콤보 = BP 후딜"), ResolveRestTime(false, true, 0.7f, 1.5f), 1.5f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEnemyAttackAssetPathsTest, "Windless.EnemyAI.Attack.AssetPaths",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FEnemyAttackAssetPathsTest::RunTest(const FString& Parameters)
{
	const FSoftObjectPath montagePath(FString(TEXT("/Game/Test/AM_Attack.AM_Attack")));
	const FSoftObjectPath soundPath(FString(TEXT("/Game/Test/S_Windup.S_Windup")));

	FEnemyAttackRow light;
	light.montage = TSoftObjectPtr<UAnimMontage>(montagePath);

	FEnemyAttackRow heavy;
	heavy.montage = TSoftObjectPtr<UAnimMontage>(montagePath);
	heavy.windupSound = TSoftObjectPtr<USoundBase>(soundPath);

	const FEnemyAttackRow empty;
	const TArray<const FEnemyAttackRow*> attacks = { &light, &heavy, &empty, nullptr };

	const TArray<FSoftObjectPath> paths = CollectAssetPaths(attacks);
	TestEqual(TEXT("중복과 빈 경로 제외"), paths.Num(), 2);
	TestTrue(TEXT("몽타주 포함"), paths.Contains(montagePath));
	TestTrue(TEXT("효과음 포함"), paths.Contains(soundPath));
	TestEqual(TEXT("공격이 없으면 빈 목록"), CollectAssetPaths({}).Num(), 0);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS