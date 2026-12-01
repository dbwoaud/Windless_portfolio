#include "Components/PlayerActionStateComponent.h"

UPlayerActionStateComponent::UPlayerActionStateComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UPlayerActionStateComponent::TryEnter(EActionState next)
{
	if (!CanTransition(state, next))
		return false;

	state = next;
	return true;
}

bool UPlayerActionStateComponent::Exit(EActionState expected)
{
	if (state != expected)
		return false;

	state = EActionState::EAS_Unoccupied;
	return true;
}

void UPlayerActionStateComponent::ForceReset()
{
	state = EActionState::EAS_Unoccupied;
}

bool UPlayerActionStateComponent::CanTransition(EActionState from, EActionState to)
{
	if (from == EActionState::EAS_Dead)
		return false;

	switch (to)
	{
	case EActionState::EAS_HitReaction:
	case EActionState::EAS_Knockdown:
	case EActionState::EAS_Dead:
		return true;

	case EActionState::EAS_Dodge:
		return from == EActionState::EAS_Unoccupied
			|| from == EActionState::EAS_Blocking
			|| from == EActionState::EAS_Aiming;

	case EActionState::EAS_Unoccupied:
		return false;

	default:
		return from == EActionState::EAS_Unoccupied;
	}
}