#include "Components/PlayerChaosEffectComponent.h"
#include "Camera/CameraComponent.h"
#include "Camera/CameraShakeBase.h"
#include "Camera/PlayerCameraManager.h"
#include "Characters/ChaosRules.h"
#include "Components/AttributeComponent.h"
#include "Components/TargetingComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundBase.h"

namespace
{
	const FName VignetteStrengthParameter = TEXT("VignetteStrength"); // 시야 가림 머터리얼의 강도 파라미터
}

UPlayerChaosEffectComponent::UPlayerChaosEffectComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UPlayerChaosEffectComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!targeting->IsLockedOn())
	{
		lockOnNoiseTimer = 0.f;
		forcedUnlockTimer = 0.f;
		return;
	}

	UpdateLockOnNoise(DeltaTime);
	UpdateForcedUnlock(DeltaTime);
}

void UPlayerChaosEffectComponent::Initialize(UCameraComponent* camera)
{
	attributes = GetOwner()->FindComponentByClass<UAttributeComponent>();
	targeting = GetOwner()->FindComponentByClass<UTargetingComponent>();
	if (!attributes || !targeting)
		return;

	CreateVignette(camera);
	attributes->onChaosStateChanged.AddUniqueDynamic(this, &UPlayerChaosEffectComponent::HandleChaosStateChanged);
	HandleChaosStateChanged(attributes->GetChaosState());
}

APlayerController* UPlayerChaosEffectComponent::GetPlayerController() const
{
	const APawn* pawn = GetOwner<APawn>();
	return pawn ? pawn->GetController<APlayerController>() : nullptr;
}

void UPlayerChaosEffectComponent::HandleChaosStateChanged(EChaosState newState)
{
	const bool bCollapse2 = (newState == EChaosState::ECS_Collapse2);
	const bool bCollapse3 = (newState == EChaosState::ECS_Collapse3);

	if (vignetteMID)
		vignetteMID->SetScalarParameterValue(VignetteStrengthParameter, WindlessChaos::GetVignetteStrength(newState));

	RefreshWobbleShake(bCollapse3);

	if (bCollapse3)
		targeting->ReleaseLockOn(TEXT("붕괴3 락온 차단"));

	forcedUnlockTimer = 0.f;
	SetComponentTickEnabled(bCollapse2 || attributes->GetLockOnShakeInterval() > 0.f);
}

void UPlayerChaosEffectComponent::CreateVignette(UCameraComponent* camera)
{
	if (!vignetteMaterial || !camera || vignetteMID)
		return;

	vignetteMID = UMaterialInstanceDynamic::Create(vignetteMaterial, this);
	camera->PostProcessSettings.AddBlendable(vignetteMID, 1.f);
}

void UPlayerChaosEffectComponent::RefreshWobbleShake(bool bShouldWobble)
{
	const APlayerController* controller = GetPlayerController();
	APlayerCameraManager* cameraManager = controller ? controller->PlayerCameraManager.Get() : nullptr;
	if (!cameraManager || !chaosWobbleShakeClass || bShouldWobble == bWobbleActive)
		return;

	bWobbleActive = bShouldWobble;
	if (bShouldWobble)
		cameraManager->StartCameraShake(chaosWobbleShakeClass, chaosWobbleShakeScale);
	else
		cameraManager->StopAllInstancesOfCameraShake(chaosWobbleShakeClass, false);
}

void UPlayerChaosEffectComponent::UpdateLockOnNoise(float DeltaTime)
{
	const float interval = attributes->GetLockOnShakeInterval();
	if (interval <= 0.f || !lockOnNoiseShakeClass)
		return;

	lockOnNoiseTimer += DeltaTime;
	if (lockOnNoiseTimer < interval)
		return;

	lockOnNoiseTimer = 0.f;
	if (APlayerController* controller = GetPlayerController())
		controller->ClientStartCameraShake(lockOnNoiseShakeClass);
}

void UPlayerChaosEffectComponent::UpdateForcedUnlock(float DeltaTime)
{
	if (attributes->GetChaosState() != EChaosState::ECS_Collapse2)
		return;

	forcedUnlockTimer += DeltaTime;
	if (forcedUnlockTimer < attributes->GetLockOnBreakInterval())
		return;

	forcedUnlockTimer = 0.f;
	if (FMath::FRandRange(0.f, 100.f) > attributes->GetLockOnBreakChance())
		return;

	targeting->ReleaseLockOn(TEXT("붕괴2 강제 해제"));
	if (lockOnForcedBreakSound)
		UGameplayStatics::PlaySound2D(this, lockOnForcedBreakSound);
}