#include "Enemy/AI/EnemyInterrupt.h"

EEnemyInterrupt EnemyInterrupt::ToInterrupt(EStaggerResult result)
{
	switch (result)
	{
	case EStaggerResult::ESR_Weak:   return EEnemyInterrupt::EIN_StaggerWeak;
	case EStaggerResult::ESR_Strong: return EEnemyInterrupt::EIN_StaggerStrong;
	default:                         return EEnemyInterrupt::EIN_None;
	}
}

EInterruptHitAction EnemyInterrupt::ResolveRehit(EEnemyInterrupt current, EStaggerResult result)
{
	const EEnemyInterrupt incoming = ToInterrupt(result);
	if (incoming == EEnemyInterrupt::EIN_None)
		return EInterruptHitAction::EIHA_None;

	switch (current)
	{
	case EEnemyInterrupt::EIN_StaggerWeak:
		return incoming == EEnemyInterrupt::EIN_StaggerStrong ? EInterruptHitAction::EIHA_Promote : EInterruptHitAction::EIHA_Restart;

	case EEnemyInterrupt::EIN_StaggerStrong:
		return incoming == EEnemyInterrupt::EIN_StaggerStrong ? EInterruptHitAction::EIHA_Relaunch : EInterruptHitAction::EIHA_HpOnly;

	default:
		return EInterruptHitAction::EIHA_Begin;
	}
}

const TCHAR* EnemyInterrupt::GetInterruptName(EEnemyInterrupt interrupt)
{
	switch (interrupt)
	{
	case EEnemyInterrupt::EIN_StaggerWeak:   return TEXT("약한 경직");
	case EEnemyInterrupt::EIN_StaggerStrong: return TEXT("강한 경직");
	default:                                 return TEXT("없음");
	}
}

const TCHAR* EnemyInterrupt::GetHitActionName(EInterruptHitAction action)
{
	switch (action)
	{
	case EInterruptHitAction::EIHA_Begin:    return TEXT("시작");
	case EInterruptHitAction::EIHA_Restart:  return TEXT("다시 시작");
	case EInterruptHitAction::EIHA_Promote:  return TEXT("강한 경직으로 승격");
	case EInterruptHitAction::EIHA_Relaunch: return TEXT("다시 날림");
	case EInterruptHitAction::EIHA_HpOnly:   return TEXT("HP만 감소");
	default:                                 return TEXT("변화 없음");
	}
}
