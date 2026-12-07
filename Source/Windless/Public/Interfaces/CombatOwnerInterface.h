#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Characters/CombatTypes.h"
#include "CombatOwnerInterface.generated.h"

class AWeapon;
class UAnimMontage;

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UCombatOwnerInterface : public UInterface
{
	GENERATED_BODY()
};

class WINDLESS_API ICombatOwnerInterface
{
	GENERATED_BODY()

public:
	/* 행동 가능 판정 */
	virtual bool CanAttack() = 0; // 공격 가능한 상태인지 확인하는 함수
	virtual bool CheckActionDelay() const = 0; // 액션 딜레이 중인지 확인하는 함수
	virtual bool IsMounted() const = 0; // 탈것에 타고 있는지 확인하는 함수


	/* 스태미나 */
	virtual float GetCurrentStamina() const = 0; // 현재 스태미나를 반환하는 함수
	virtual void ConsumeStamina(float cost) = 0; // 스태미나를 소모하는 함수
	virtual bool HasEnoughAttackStamina(const AWeapon* weapon, EAttackType attackType) const = 0; // 공격 스태미나가 충분한지 확인하는 함수


	/* 근접 공격 */
	virtual void BeginAttack() = 0; // 공격을 시작하는 함수
	virtual bool PerformAttack(AWeapon* weapon, EAttackType attackType, UAnimMontage* montage) = 0; // 공격을 수행하는 함수
	virtual bool JumpToAttackSection(UAnimMontage* montage, FName sectionName) = 0; // 공격 몽타주 섹션을 이동하는 함수
	virtual bool ContinueAttackCombo(AWeapon* weapon, EAttackType attackType, UAnimMontage* montage, FName sectionName) = 0; // 콤보를 이어가는 함수
	virtual void MarkCombatEngaged() = 0; // 전투 상태 타이머를 갱신하는 함수


	/* 원거리 공격 */
	virtual void EnterAimState() = 0; // 활 조준 상태로 진입하는 함수
	virtual void ExitAimState() = 0; // 활 조준 상태를 해제하는 함수
	virtual void BeginBowShotRecovery() = 0; // 활 발사 후딜로 전환하는 함수


	/* 방어 */
	virtual void EnterGuardState() = 0; // 방어 상태로 진입하는 함수
	virtual void ExitGuardState() = 0; // 방어 상태를 해제하는 함수
};