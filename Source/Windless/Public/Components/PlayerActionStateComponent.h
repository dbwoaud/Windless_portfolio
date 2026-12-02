#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Characters/CharacterTypes.h"
#include "PlayerActionStateComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnActionStateChanged, EActionState, EActionState);

/*
 * 플레이어 행동 상태 머신 컴포넌트
 */

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WINDLESS_API UPlayerActionStateComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerActionStateComponent();


	/* 조회 */
	UFUNCTION(BlueprintPure, Category = "State")
	EActionState GetState() const { return state; } // 현재 행동 상태를 반환하는 함수

	bool IsIn(EActionState checkState) const { return state == checkState; } // 특정 상태인지 확인하는 함수
	bool IsFree() const { return state == EActionState::EAS_Unoccupied; } // 아무 행동도 하지 않는 상태인지 확인하는 함수
	bool CanEnter(EActionState next) const { return CanTransition(state, next); } // 해당 상태로 들어갈 수 있는지 확인하는 함수


	/* 전이 */
	bool TryEnter(EActionState next); // 전이 규칙이 허용하면 next 상태로 전이하는 함수
	bool Exit(EActionState expected); // 현재 상태가 expected일 때 Unoccupied 상태로 전이하는 함수
	void ForceReset(); // 무조건 Unoccupied로 상태를 전이하는 함수


	/* 전이 규칙 */
	static bool CanTransition(EActionState from, EActionState to); // from에서 to로 전이할 수 있는지 판정하는 함수


	/* 델리게이트 */
	FOnActionStateChanged onStateChanged; // 상태 변경 시 호출되는 델리게이트

private:
	/* 상태 */
	void SetState(EActionState next); // 상태를 설정하는 함수

	UPROPERTY(VisibleInstanceOnly, Category = "State")
	EActionState state = EActionState::EAS_Unoccupied; // 현재 행동 상태
};