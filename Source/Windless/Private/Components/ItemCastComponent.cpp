#include "Components/ItemCastComponent.h"
#include "Components/InventoryComponent.h"
#include "Components/PlayerActionStateComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "Windless/DebugMacro.h"

UItemCastComponent::UItemCastComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UItemCastComponent::TryUseItem(int64 instanceUID, EBodyPart targetPart)
{
	if (!inventory || !actionStates || !actionStates->IsFree())
		return false;

	const float castTime = inventory->GetItemCastTime(instanceUID);
	if (castTime <= 0.f)
		return ApplyItem(instanceUID, targetPart);

	if (!actionStates->TryEnter(EActionState::EAS_UsingItem))
		return false;

	castingItemUID = instanceUID;
	castingTargetPart = targetPart;
	phase = EItemCastPhase::Casting;
	onCastStateChanged.Broadcast(true, inventory->GetItemMoveSpeedRate(instanceUID));

	GetWorld()->GetTimerManager().SetTimer(castTimer, this, &UItemCastComponent::FinishCast, castTime, false);
	UE_LOG(LogWindless, Log, TEXT("[시전] 시작 (%.2f초)"), castTime);
	return true;
}

void UItemCastComponent::CancelCast(bool bConsumeItem)
{
	if (phase == EItemCastPhase::None)
		return;

	if (bConsumeItem && inventory && castingItemUID != 0)
		inventory->RemoveInstance(castingItemUID, 1);

	ResetCast();
	onCastStateChanged.Broadcast(false, 1.f);

	if (actionStates)
		actionStates->Exit(EActionState::EAS_UsingItem);
}

void UItemCastComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* owner = GetOwner();
	inventory = owner->FindComponentByClass<UInventoryComponent>();
	actionStates = owner->FindComponentByClass<UPlayerActionStateComponent>();

	if (actionStates)
		actionStates->onStateChanged.AddUObject(this, &UItemCastComponent::HandleActionStateChanged);
}

bool UItemCastComponent::ApplyItem(int64 instanceUID, EBodyPart targetPart)
{
	const FName itemId = inventory->FindInstance(instanceUID).itemId;

	const bool bUsed = (targetPart == EBodyPart::EBP_None)
		? inventory->UseItem(instanceUID)
		: inventory->UseItemOnPart(instanceUID, targetPart);

	if (bUsed)
		onItemUsed.Broadcast(itemId);

	return bUsed;
}

void UItemCastComponent::FinishCast()
{
	if (inventory && castingItemUID != 0)
		ApplyItem(castingItemUID, castingTargetPart);

	castingItemUID = 0;
	castingTargetPart = EBodyPart::EBP_None;

	if (recoveryTime > 0.f && actionStates && actionStates->IsIn(EActionState::EAS_UsingItem))
	{
		phase = EItemCastPhase::Recovery;
		GetWorld()->GetTimerManager().SetTimer(recoveryTimer, this, &UItemCastComponent::EndRecovery, recoveryTime, false);
		UE_LOG(LogWindless, Log, TEXT("[시전] 완료 - 후딜 %.2f초"), recoveryTime);
		return;
	}

	EndRecovery();
}

void UItemCastComponent::EndRecovery()
{
	ResetCast();
	onCastStateChanged.Broadcast(false, 1.f);

	if (actionStates && actionStates->Exit(EActionState::EAS_UsingItem))
		UE_LOG(LogWindless, Log, TEXT("[시전] 후딜 종료 - 행동 가능"));
}

void UItemCastComponent::ResetCast()
{
	if (UWorld* world = GetWorld())
	{
		world->GetTimerManager().ClearTimer(castTimer);
		world->GetTimerManager().ClearTimer(recoveryTimer);
	}

	castingItemUID = 0;
	castingTargetPart = EBodyPart::EBP_None;
	phase = EItemCastPhase::None;
}

void UItemCastComponent::HandleActionStateChanged(EActionState previous, EActionState next)
{
	if (phase != EItemCastPhase::None && previous == EActionState::EAS_UsingItem)
		CancelCast(true);
}