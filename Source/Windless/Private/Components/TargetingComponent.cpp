#include "Components/TargetingComponent.h"
#include "Blueprint/UserWidget.h"
#include "Components/BodyPartComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Windless/DebugMacro.h"

UTargetingComponent::UTargetingComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	targetObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));
	visibilityTraceChannel = UEngineTypes::ConvertToTraceType(ECC_Visibility);
}

void UTargetingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bLockActive)
		return;

	if (!IsValidTargetActor(currentTarget)) // 락온 대상 사망 시 즉시 해제
	{
		BreakLock(TEXT("대상 사망 또는 제거"));
		return;
	}

	if (!IsWithinRange(currentTarget, breakLockDistance)) // 락온 범위 이탈 시 즉시 해제
	{
		BreakLock(TEXT("거리 이탈"));
		return;
	}

	if (HasLineOfSight(currentTarget)) // 시야 차단 시 해제
		lostSightTime = 0.f;
	else
	{
		lostSightTime += DeltaTime;
		if (lostSightTime >= lineOfSightGraceTime)
		{
			BreakLock(TEXT("시야 차단"));
			return;
		}
	}

	UpdateCameraOnTarget(DeltaTime);
}

void UTargetingComponent::ToggleLockOn()
{
	if (bLockActive)
		BreakLock(TEXT("입력 해제"));
	else
		FindAndLockTarget();
}

void UTargetingComponent::ReleaseLockOn(const TCHAR* reason)
{
	if (bLockActive)
		BreakLock(reason);
}

void UTargetingComponent::SwitchTarget(float direction)
{
	if (!bLockActive || FMath::IsNearlyZero(direction)) // 락온 상태가 아니거나 입력이 약하면 무시
		return;

	if (GetWorld()->GetTimeSeconds() - lastSwitchTime < switchCoolTime) // 쿨타임 중이면 무시
		return;

	AActor* newTarget = FindSwitchTarget(direction);
	if (newTarget)
	{
		lastSwitchTime = GetWorld()->GetTimeSeconds();
		SetLockTarget(newTarget);
		UE_LOG(LogWindless, Log, TEXT("[락온] 대상 전환 -> %s"), *newTarget->GetName());
	}
}

void UTargetingComponent::BeginPlay()
{
	Super::BeginPlay();

	ownerCharacter = Cast<ACharacter>(GetOwner());
	if (ownerCharacter)
	{
		playerController = Cast<APlayerController>(ownerCharacter->GetController());
		ownerBodyParts = ownerCharacter->FindComponentByClass<UBodyPartComponent>();
	}

	CreateLockOnMarker();
}

void UTargetingComponent::FindAndLockTarget()
{
	if (!playerController && ownerCharacter)
		playerController = Cast<APlayerController>(ownerCharacter->GetController());

	if (!ownerCharacter || !playerController)
		return;

	TArray<AActor*> candidates;
	CollectCandidates(candidates);

	AActor* best = FindBestTarget(candidates);
	if (!best)
	{
		UE_LOG(LogWindless, Log, TEXT("[락온] 대상 없음 (후보 %d)"), candidates.Num());
		return;
	}

	SetLockTarget(best);
	UE_LOG(LogWindless, Log, TEXT("[락온] 대상 고정 -> %s"), *best->GetName());
}

void UTargetingComponent::SetLockTarget(AActor* newTarget)
{
	currentTarget = newTarget;
	bLockActive = true;
	lostSightTime = 0.f;
	ShowLockOnMarker(newTarget);
	OnTargetChanged.Broadcast(currentTarget);
	SetComponentTickEnabled(true);
}

void UTargetingComponent::BreakLock(const TCHAR* reason)
{
	if (!bLockActive)
		return;

	currentTarget = nullptr;
	bLockActive = false;
	lostSightTime = 0.f;
	HideLockOnMarker();

	UE_LOG(LogWindless, Log, TEXT("[락온] 해제 (%s)"), reason);
	OnTargetChanged.Broadcast(nullptr);
	SetComponentTickEnabled(false);
}

void UTargetingComponent::CollectCandidates(TArray<AActor*>& outCandidates) const
{
	if (!ownerCharacter)
		return;

	TArray<AActor*> actorsToIgnore;
	actorsToIgnore.Add(ownerCharacter);
	TArray<AActor*> foundActors;
	UKismetSystemLibrary::SphereOverlapActors(
		this,
		ownerCharacter->GetActorLocation(),
		searchSphereRadius,
		targetObjectTypes,
		APawn::StaticClass(),
		actorsToIgnore,
		foundActors
	);

	for (AActor* candidate : foundActors)
	{
		if (IsCandidateEligible(candidate))
			outCandidates.Add(candidate);
	}
}

bool UTargetingComponent::IsCandidateEligible(AActor* candidate) const
{
	return IsValidTargetActor(candidate) &&
		IsWithinRange(candidate, maxLockOnDistance) &&
		HasLineOfSight(candidate);
}

bool UTargetingComponent::IsValidTargetActor(const AActor* candidate) const
{
	if (!IsValid(candidate) || candidate == ownerCharacter.Get()) // 무효 액터와 자기 자신이면 제외
		return false;

	if (!requiredTag.IsNone() && !candidate->ActorHasTag(requiredTag)) // 적 태그가 없으면 제외
		return false;

	if (!deadTag.IsNone() && candidate->ActorHasTag(deadTag)) // 사망 태그가 있으면 제외
		return false;

	if (candidate->IsActorBeingDestroyed()) // 파괴 중인 액터는 제외
		return false;

	return true;
}

bool UTargetingComponent::IsWithinRange(const AActor* candidate, float baseRange) const
{
	if (!ownerCharacter || !candidate)
		return false;

	float rangeMult = 1.0f;
	if (ownerBodyParts)
		rangeMult = ownerBodyParts->GetLockOnRangeMultiplier();

	const float range = baseRange * rangeMult;
	return FVector::DistSquared(ownerCharacter->GetActorLocation(), candidate->GetActorLocation()) <= FMath::Square(range);
}

bool UTargetingComponent::HasLineOfSight(const AActor* target) const
{
	if (!ownerCharacter || !target)
		return false;

	FHitResult hit;
	const FVector start = ownerCharacter->GetActorLocation();
	const FVector end = GetTargetingLocation(target);

	TArray<AActor*> actorsToIgnore;
	actorsToIgnore.Add(ownerCharacter);
	actorsToIgnore.Add(const_cast<AActor*>(target));

	const bool bHit = UKismetSystemLibrary::LineTraceSingle(
		this, start, end,
		visibilityTraceChannel,
		false, actorsToIgnore,
		EDrawDebugTrace::None,
		hit, true
	);

	return !bHit;
}

bool UTargetingComponent::GetScreenPosition(const AActor* target, FVector2D& outScreenPos) const
{
	if (!playerController || !target)
		return false;

	const FVector targetLocation = GetTargetingLocation(target);
	return playerController->ProjectWorldLocationToScreen(targetLocation, outScreenPos, false);
}

AActor* UTargetingComponent::FindBestTarget(const TArray<AActor*>& candidates) const
{
	if (candidates.Num() == 0 || !playerController)
		return nullptr;

	int32 viewportSizeX = 0, viewportSizeY = 0;
	playerController->GetViewportSize(viewportSizeX, viewportSizeY);
	if (viewportSizeX <= 0 || viewportSizeY <= 0)
		return nullptr;

	const FVector2D screenCenter(viewportSizeX * 0.5f, viewportSizeY * 0.5f);
	const float halfDiagonal = screenCenter.Size();

	AActor* best = nullptr;
	float bestScore = TNumericLimits<float>::Max();

	for (AActor* candidate : candidates)
	{
		FVector2D screenPos;
		if (!GetScreenPosition(candidate, screenPos)) // 카메라 뒤편 대상이면 무시
			continue;

		const float screenDistance = FVector2D::Distance(screenPos, screenCenter) / halfDiagonal;
		if (screenDistance > maxScreenDistance) // 화면 가장자리의 대상이면 무시
			continue;

		const float worldDistance = FVector::Distance(ownerCharacter->GetActorLocation(), candidate->GetActorLocation());
		const float normalizedDistance = worldDistance / maxLockOnDistance;
		const float score = (screenDistance * screenCenterWeight) + (normalizedDistance * distanceWeight);
		if (score < bestScore)
		{
			bestScore = score;
			best = candidate;
		}
	}

	return best;
}

FVector UTargetingComponent::GetTargetingLocation(const AActor* target) const
{
	return target ? target->GetActorLocation() : FVector::ZeroVector;
}

AActor* UTargetingComponent::FindSwitchTarget(float direction) const
{
	if (!currentTarget || !playerController)
		return nullptr;

	TArray<AActor*> candidates;
	CollectCandidates(candidates);

	FVector2D currentScreenPos;
	if (!GetScreenPosition(currentTarget, currentScreenPos)) // 현재 타겟의 스크린 좌표를 구할 수 없으면 무시
		return nullptr;

	AActor* best = nullptr;
	float bestScore = TNumericLimits<float>::Max();

	for (AActor* candidate : candidates)
	{
		if (candidate == currentTarget) // 현재 락온 대상이면 무시
			continue;

		FVector2D screenPos;
		if (!GetScreenPosition(candidate, screenPos)) // 카메라 뒤편 대상이면 무시
			continue;

		const float deltaX = screenPos.X - currentScreenPos.X;
		if (FMath::Sign(deltaX) != FMath::Sign(direction)) // 입력 방향과 다른 쪽에 위치한 대상이면 무시
			continue;

		const float horizontalDistance = FMath::Abs(deltaX);
		const float verticalDistance = FMath::Abs(screenPos.Y - currentScreenPos.Y);
		const float score = horizontalDistance + verticalDistance * 0.5f;
		if (score < bestScore)
		{
			bestScore = score;
			best = candidate;
		}
	}

	return best;
}

void UTargetingComponent::UpdateCameraOnTarget(float DeltaTime)
{
	if (!ownerCharacter || !playerController || !currentTarget)
		return;

	const FVector playerLocation = ownerCharacter->GetActorLocation();
	const FVector targetLocation = GetTargetingLocation(currentTarget);

	FRotator lookAt = UKismetMathLibrary::FindLookAtRotation(playerLocation, targetLocation);
	lookAt.Pitch += targetPitchOffset;
	lookAt.Roll = 0.f;

	const FRotator currentRotation = playerController->GetControlRotation();
	const FRotator newRotation = UKismetMathLibrary::RInterpTo(currentRotation, lookAt, DeltaTime, cameraInterpSpeed);
	playerController->SetControlRotation(newRotation);
}

void UTargetingComponent::CreateLockOnMarker()
{
	AActor* owner = GetOwner();
	if (!lockOnMarkerClass || !owner)
		return;

	lockOnMarker = NewObject<UWidgetComponent>(owner, TEXT("LockOnMarker"));
	lockOnMarker->SetWidgetSpace(EWidgetSpace::Screen);
	lockOnMarker->SetWidgetClass(lockOnMarkerClass);
	lockOnMarker->SetDrawSize(lockOnMarkerSize);
	lockOnMarker->SetPivot(FVector2D(0.5f, 0.5f));
	lockOnMarker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	lockOnMarker->SetupAttachment(owner->GetRootComponent());
	lockOnMarker->RegisterComponent();
	lockOnMarker->SetVisibility(false);
}

void UTargetingComponent::ShowLockOnMarker(AActor* target)
{
	if (!lockOnMarker || !target || !target->GetRootComponent())
		return;

	lockOnMarker->AttachToComponent(target->GetRootComponent(), FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	lockOnMarker->SetRelativeLocation(lockOnMarkerOffset);
	lockOnMarker->SetVisibility(true);
}

void UTargetingComponent::HideLockOnMarker()
{
	if (!lockOnMarker)
		return;

	lockOnMarker->SetVisibility(false);
	if (AActor* owner = GetOwner())
		lockOnMarker->AttachToComponent(owner->GetRootComponent(), FAttachmentTransformRules::SnapToTargetNotIncludingScale);
}