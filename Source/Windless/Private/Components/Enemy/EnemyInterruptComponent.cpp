#include "Components/Enemy/EnemyInterruptComponent.h"
#include "Enemy/AI/EnemyAISettings.h"
#include "Characters/BaseCharacter.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Engine.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Windless/DebugMacro.h"

namespace
{
	constexpr float InterruptMinPlayRate = 0.5f;
	constexpr float InterruptMaxPlayRate = 2.0f;
	constexpr float HitReactBlendOut = 0.15f;
	constexpr float KnockdownBlendOut = 0.25f;
}

UEnemyInterruptComponent::UEnemyInterruptComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UEnemyInterruptComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!IsInterrupted())
	{
		SetComponentTickEnabled(false);
		return;
	}

	elapsed += DeltaTime;
	if (current == EEnemyInterrupt::EIN_StaggerStrong)
		strongMotion.Advance(GetOwnerCharacter(), elapsed);

	DrawInterruptDebug();

	if (elapsed >= duration)
		EndInterrupt();
}

void UEnemyInterruptComponent::ApplyStagger(EStaggerResult result, const FVector& fromLocation)
{
	const EInterruptHitAction action = EnemyInterrupt::ResolveRehit(current, result);
	switch (action)
	{
	case EInterruptHitAction::EIHA_Begin:
		if (result == EStaggerResult::ESR_Strong)
			StartStrongStagger(action, fromLocation);
		else
			StartWeakStagger(action);
		break;

	case EInterruptHitAction::EIHA_Restart:
		StartWeakStagger(action);
		break;

	case EInterruptHitAction::EIHA_Promote:
	case EInterruptHitAction::EIHA_Relaunch:
		StartStrongStagger(action, fromLocation);
		break;

	case EInterruptHitAction::EIHA_HpOnly:
		if (bLogInterrupts)
			UE_LOG(LogWindless, Log, TEXT("[경직] %s 강한 경직 중 약한 결정"), *GetOwner()->GetName());
		break;

	default:
		break;
	}
}

void UEnemyInterruptComponent::CancelInterrupt()
{
	if (!IsInterrupted())
		return;

	RestoreRotation();
	ResetInterrupt();
	bStaggerRecovered = false;
}

bool UEnemyInterruptComponent::ConsumeStaggerRecovered()
{
	const bool bRecovered = bStaggerRecovered;
	bStaggerRecovered = false;
	return bRecovered;
}

void UEnemyInterruptComponent::StartWeakStagger(EInterruptHitAction action)
{
	const UEnemyAISettings* settings = UEnemyAISettings::Get();
	const float weakTime = settings ? settings->weakStaggerTime : 0.6f;
	const float remainingBefore = GetRemaining();

	current = EEnemyInterrupt::EIN_StaggerWeak;
	duration = weakTime;
	elapsed = 0.f;
	bStaggerRecovered = false;
	SetComponentTickEnabled(true);

	const float playRate = SyncHitReactMontage(weakTime);

	if (!bLogInterrupts)
		return;

	const FString remainingText = action == EInterruptHitAction::EIHA_Begin ? FString() : FString::Printf(TEXT(" (남은 %.2f초에서)"), remainingBefore);
	const FString montageText = playRate > 0.f ? FString::Printf(TEXT("피격 몽타주 x%.2f"), playRate) : FString(TEXT("피격 몽타주 없음"));

	UE_LOG(LogWindless, Log, TEXT("[경직] %s 끼어들기 %s: 약한 경직 %.2f초%s, %s"), *GetOwner()->GetName(), EnemyInterrupt::GetHitActionName(action),
		weakTime, *remainingText, *montageText);
}

void UEnemyInterruptComponent::EndInterrupt()
{
	const EEnemyInterrupt ended = current;
	const float endedTime = elapsed;

	StopHitReactMontage();
	strongMotion.Stop(GetOwnerCharacter(), KnockdownBlendOut);
	RestoreRotation();
	ResetInterrupt();
	bStaggerRecovered = true;

	if (bLogInterrupts)
		UE_LOG(LogWindless, Log, TEXT("[경직] %s %s 회복 (%.2f초) - 다음 선택 1회: 뒤로 빠지기 x2, 공격 묶음 x0.5"),
			*GetOwner()->GetName(), EnemyInterrupt::GetInterruptName(ended), endedTime);

	onInterruptEnded.ExecuteIfBound();
}

void UEnemyInterruptComponent::ResetInterrupt()
{
	current = EEnemyInterrupt::EIN_None;
	strongMotion.Reset();
	duration = 0.f;
	elapsed = 0.f;
	SetComponentTickEnabled(false);
}

void UEnemyInterruptComponent::StartStrongStagger(EInterruptHitAction action, const FVector& fromLocation)
{
	const float remainingBefore = GetRemaining();

	if (current == EEnemyInterrupt::EIN_StaggerWeak)
		StopHitReactMontage();

	LockRotation();
	strongMotion.Start(GetOwnerCharacter(), fromLocation);

	current = EEnemyInterrupt::EIN_StaggerStrong;
	duration = strongMotion.GetTimes().GetTotal();
	elapsed = 0.f;
	bStaggerRecovered = false;
	SetComponentTickEnabled(true);

	if (bLogInterrupts)
	{
		const FString remainingText = action == EInterruptHitAction::EIHA_Begin ? FString() : FString::Printf(TEXT(" (남은 %.2f초에서)"), remainingBefore);
		UE_LOG(LogWindless, Log, TEXT("[경직] %s 끼어들기 %s: 강한 경직 %.2f초%s"),
			*GetOwner()->GetName(), EnemyInterrupt::GetHitActionName(action), duration, *remainingText);
	}
}

void UEnemyInterruptComponent::LockRotation()
{
	const ACharacter* character = Cast<ACharacter>(GetOwner());
	UCharacterMovementComponent* movement = character ? character->GetCharacterMovement() : nullptr;
	if (!movement || bRotationLocked)
		return;

	bSavedOrientToMovement = movement->bOrientRotationToMovement;
	movement->bOrientRotationToMovement = false;
	bRotationLocked = true;
}

void UEnemyInterruptComponent::RestoreRotation()
{
	if (!bRotationLocked)
		return;

	const ACharacter* character = Cast<ACharacter>(GetOwner());
	if (UCharacterMovementComponent* movement = character ? character->GetCharacterMovement() : nullptr)
		movement->bOrientRotationToMovement = bSavedOrientToMovement;

	bRotationLocked = false;
}

float UEnemyInterruptComponent::SyncHitReactMontage(float time)
{
	const ABaseCharacter* character = Cast<ABaseCharacter>(GetOwner());
	UAnimMontage* montage = character ? character->GetHitReactMontage() : nullptr;
	UAnimInstance* anim = GetAnimInstance();
	if (!montage || !anim || time <= 0.f || !anim->Montage_IsPlaying(montage))
		return 0.f;

	const int32 sectionIndex = montage->GetSectionIndex(anim->Montage_GetCurrentSection(montage));
	const float clipLength = sectionIndex != INDEX_NONE ? montage->GetSectionLength(sectionIndex) : montage->GetPlayLength();
	const float playRate = clipLength / time;
	anim->Montage_SetPlayRate(montage, playRate);

	if (!bWarnedMontageRate && (playRate < InterruptMinPlayRate || playRate > InterruptMaxPlayRate))
	{
		bWarnedMontageRate = true;
		UE_LOG(LogWindless, Warning, TEXT("[경직] %s 피격 몽타주 재생 속도 x%.2f (섹션 %.2f초 / 경직 %.2f초)"),
			*GetOwner()->GetName(), playRate, clipLength, time);
	}
	return playRate;
}

void UEnemyInterruptComponent::StopHitReactMontage()
{
	const ABaseCharacter* character = Cast<ABaseCharacter>(GetOwner());
	UAnimMontage* montage = character ? character->GetHitReactMontage() : nullptr;
	UAnimInstance* anim = GetAnimInstance();
	if (montage && anim && anim->Montage_IsPlaying(montage))
		anim->Montage_Stop(HitReactBlendOut, montage);
}

ABaseCharacter* UEnemyInterruptComponent::GetOwnerCharacter() const
{
	return Cast<ABaseCharacter>(GetOwner());
}

UAnimInstance* UEnemyInterruptComponent::GetAnimInstance() const
{
	const ABaseCharacter* character = GetOwnerCharacter();
	return character && character->GetMesh() ? character->GetMesh()->GetAnimInstance() : nullptr;
}

void UEnemyInterruptComponent::DrawInterruptDebug() const
{
	if (!bDrawInterrupt || !GEngine || !GetOwner())
		return;

	const uint64 key = 0x20000000ull + GetOwner()->GetUniqueID();
	GEngine->AddOnScreenDebugMessage(key, 0.f, FColor::Cyan, FString::Printf(TEXT("%s %s%s %.2f초"),
		*GetOwner()->GetName(), EnemyInterrupt::GetInterruptName(current),
		current == EEnemyInterrupt::EIN_StaggerStrong ? *FString::Printf(TEXT("(%s)"), StrongStagger::GetPhaseName(strongMotion.GetPhase())) : TEXT(""), // ★수정
		GetRemaining()));
}
