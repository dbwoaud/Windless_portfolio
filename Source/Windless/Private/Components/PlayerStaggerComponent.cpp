#include "Components/PlayerStaggerComponent.h"
#include "Characters/BaseCharacter.h"
#include "Engine/Engine.h"
#include "Windless/DebugMacro.h"

namespace
{
	constexpr float GetUpBlendOut = 0.25f;
	constexpr float RollGetUpBlendOut = 0.1f;
}

UPlayerStaggerComponent::UPlayerStaggerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UPlayerStaggerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!IsStrongStaggered())
	{
		SetComponentTickEnabled(false);
		return;
	}

	elapsed += DeltaTime;
	if (!motion.Advance(GetOwnerCharacter(), elapsed))
	{
		FinishStagger(TEXT("기상 끝"), GetUpBlendOut);
		return;
	}

	DrawStaggerDebug();
}

void UPlayerStaggerComponent::BeginStrongStagger(const FVector& fromLocation)
{
	if (IsStrongStaggered())
		return;

	elapsed = 0.f;
	SetComponentTickEnabled(true);
	motion.Start(GetOwnerCharacter(), fromLocation);

	if (bLogStagger)
		UE_LOG(LogWindless, Log, TEXT("[경직] %s 강한 경직 시작: %.2f초, 전 구간 무적"), *GetOwner()->GetName(), motion.GetTimes().GetTotal());
}

bool UPlayerStaggerComponent::TryRollGetUp()
{
	if (GetPhase() != EStrongStaggerPhase::ESSP_Down)
		return false;

	FinishStagger(TEXT("구르며 기상"), RollGetUpBlendOut);
	return true;
}

void UPlayerStaggerComponent::CancelStagger()
{
	if (!IsStrongStaggered())
		return;

	ResetStagger();
}

void UPlayerStaggerComponent::FinishStagger(const TCHAR* reason, float blendOut)
{
	const float endedTime = elapsed;

	motion.Stop(GetOwnerCharacter(), blendOut);
	ResetStagger();

	if (bLogStagger)
		UE_LOG(LogWindless, Log, TEXT("[경직] %s 강한 경직 끝 (%s, %.2f초)"), *GetOwner()->GetName(), reason, endedTime);

	onStrongStaggerEnded.ExecuteIfBound();
}

void UPlayerStaggerComponent::ResetStagger()
{
	motion.Reset();
	elapsed = 0.f;
	SetComponentTickEnabled(false);
}

ABaseCharacter* UPlayerStaggerComponent::GetOwnerCharacter() const
{
	return Cast<ABaseCharacter>(GetOwner());
}

void UPlayerStaggerComponent::DrawStaggerDebug() const
{
	if (!bDrawStagger || !GEngine || !GetOwner())
		return;

	const uint64 key = 0x30000000ull + GetOwner()->GetUniqueID();
	GEngine->AddOnScreenDebugMessage(key, 0.f, FColor::Orange, FString::Printf(TEXT("%s 강한 경직(%s) %.2f초 - 무적"),
		*GetOwner()->GetName(), StrongStagger::GetPhaseName(GetPhase()), GetRemaining()));
}
