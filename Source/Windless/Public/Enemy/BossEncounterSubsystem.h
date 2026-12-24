#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "BossEncounterSubsystem.generated.h"

class ABoss;

DECLARE_MULTICAST_DELEGATE(FOnBossEncounterUpdated);

UCLASS()
class WINDLESS_API UBossEncounterSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	/* 전투 진행 */
	bool BeginEncounter(ABoss* boss); // 보스 전투를 시작하는 함수
	void EndEncounter(ABoss* boss); // 보스 전투를 종료하는 함수
	void NotifyHealthChanged(ABoss* boss); // 보스의 체력 변경을 알리는 함수


	/* 델리게이트 */
	FOnBossEncounterUpdated onEncounterUpdated; // 전투 시작, 체력 변경, 종료 시 실행되는 델리게이트

private:
	UPROPERTY()
	TObjectPtr<ABoss> activeBoss = nullptr; // 현재 싸우는 보스

public:
	/* 변수의 Getter 함수 */
	FORCEINLINE ABoss* GetActiveBoss() const { return activeBoss; }
};