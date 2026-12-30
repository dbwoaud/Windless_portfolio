#include "Characters/StrongStagger.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Characters/BaseCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Enemy/AI/EnemyAISettings.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Windless/DebugMacro.h"

namespace
{
	constexpr float KnockdownMinPlayRate = 0.5f;
	constexpr float KnockdownMaxPlayRate = 2.0f;

	UAnimInstance* GetKnockdownAnimInstance(const ABaseCharacter* character)
	{
		return character && character->GetMesh() ? character->GetMesh()->GetAnimInstance() : nullptr;
	}
}

EStrongStaggerPhase StrongStagger::GetPhase(const FStrongStaggerTimes& times, float elapsed)
{
	if (elapsed < times.launch)
		return EStrongStaggerPhase::ESSP_Launch;

	if (elapsed < times.launch + times.down)
		return EStrongStaggerPhase::ESSP_Down;

	if (elapsed < times.GetTotal())
		return EStrongStaggerPhase::ESSP_GetUp;

	return EStrongStaggerPhase::ESSP_Done;
}

FVector StrongStagger::ComputeLaunchDirection(const FVector& ownerLocation, const FVector& fromLocation, const FVector& ownerForward)
{
	const FVector direction = (ownerLocation - fromLocation).GetSafeNormal2D();
	return direction.IsNearlyZero() ? -ownerForward.GetSafeNormal2D() : direction;
}

FVector StrongStagger::ComputeLaunchVelocity(const FVector& direction, float distance, float time, float gravityZ)
{
	if (time <= 0.f)
		return FVector::ZeroVector;

	const FVector horizontal = direction.GetSafeNormal2D() * (distance / time);
	const float vertical = FMath::Abs(gravityZ) * time * 0.5f;
	return FVector(horizontal.X, horizontal.Y, vertical);
}

FName StrongStagger::GetSectionName(EStrongStaggerPhase phase)
{
	switch (phase)
	{
	case EStrongStaggerPhase::ESSP_Launch: return FName("Launch");
	case EStrongStaggerPhase::ESSP_Down:   return FName("Down");
	case EStrongStaggerPhase::ESSP_GetUp:  return FName("GetUp");
	default:                               return NAME_None;
	}
}

const TCHAR* StrongStagger::GetPhaseName(EStrongStaggerPhase phase)
{
	switch (phase)
	{
	case EStrongStaggerPhase::ESSP_Launch: return TEXT("날아감");
	case EStrongStaggerPhase::ESSP_Down:   return TEXT("다운");
	case EStrongStaggerPhase::ESSP_GetUp:  return TEXT("기상");
	default:                               return TEXT("끝");
	}
}

void FStrongStaggerMotion::Start(ABaseCharacter* character, const FVector& fromLocation)
{
	const UEnemyAISettings* settings = UEnemyAISettings::Get();
	times = FStrongStaggerTimes();
	if (settings)
	{
		times.launch = settings->knockbackTime;
		times.down = settings->downTime;
		times.getUp = settings->getUpTime;
	}

	Launch(character, fromLocation, settings ? settings->knockbackDistance : 3.f);
	EnterPhase(character, EStrongStaggerPhase::ESSP_Launch);
}

bool FStrongStaggerMotion::Advance(ABaseCharacter* character, float elapsed)
{
	const EStrongStaggerPhase nextPhase = StrongStagger::GetPhase(times, elapsed);
	if (nextPhase == EStrongStaggerPhase::ESSP_Done)
		return false;

	if (nextPhase != phase)
		EnterPhase(character, nextPhase);

	return true;
}

void FStrongStaggerMotion::Stop(const ABaseCharacter* character, float blendOut)
{
	UAnimMontage* montage = character ? character->GetKnockdownMontage() : nullptr;
	UAnimInstance* anim = GetKnockdownAnimInstance(character);
	if (montage && anim && anim->Montage_IsPlaying(montage))
		anim->Montage_Stop(blendOut, montage);

	Reset();
}

void FStrongStaggerMotion::Launch(ABaseCharacter* character, const FVector& fromLocation, float distance) const
{
	const UCharacterMovementComponent* movement = character ? character->GetCharacterMovement() : nullptr;
	if (!movement)
		return;

	const FVector direction = StrongStagger::ComputeLaunchDirection(character->GetActorLocation(), fromLocation, character->GetActorForwardVector());
	character->LaunchCharacter(StrongStagger::ComputeLaunchVelocity(direction, distance * 100.f, times.launch, movement->GetGravityZ()), true, true);
}

void FStrongStaggerMotion::EnterPhase(ABaseCharacter* character, EStrongStaggerPhase newPhase)
{
	phase = newPhase;

	UAnimMontage* montage = character ? character->GetKnockdownMontage() : nullptr;
	UAnimInstance* anim = GetKnockdownAnimInstance(character);
	const FName section = StrongStagger::GetSectionName(newPhase);
	const int32 sectionIndex = montage ? montage->GetSectionIndex(section) : INDEX_NONE;
	const float phaseTime = times.GetPhaseTime(newPhase);

	if (!anim || sectionIndex == INDEX_NONE || phaseTime <= 0.f)
	{
		if (!bWarnedSection)
		{
			bWarnedSection = true;
			UE_LOG(LogWindless, Warning, TEXT("[경직] %s 강한 경직 몽타주가 없거나 %s 섹션이 없음"), *GetNameSafe(character), *section.ToString());
		}
		return;
	}

	if (!anim->Montage_IsPlaying(montage))
		anim->Montage_Play(montage, 1.f);

	anim->Montage_JumpToSection(section, montage);

	const float clipLength = montage->GetSectionLength(sectionIndex);
	const float playRate = clipLength / phaseTime;
	anim->Montage_SetPlayRate(montage, playRate);

	if (!bWarnedPlayRate && (playRate < KnockdownMinPlayRate || playRate > KnockdownMaxPlayRate))
	{
		bWarnedPlayRate = true;
		UE_LOG(LogWindless, Warning, TEXT("[경직] %s 강한 경직 섹션 %s 재생 속도 x%.2f (섹션 %.2f초 / 데이터 %.2f초)"),
			*GetNameSafe(character), *section.ToString(), playRate, clipLength, phaseTime);
	}
}