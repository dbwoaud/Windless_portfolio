#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Characters/BodyPartTypes.h"
#include "Characters/CharacterTypes.h"
#include "ItemCastComponent.generated.h"

class UInventoryComponent;
class UPlayerActionStateComponent;

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnItemCastStateChanged, bool, float);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnItemUsed, FName);

enum class EItemCastPhase : uint8
{
	None,     // 시전 없음
	Casting,  // 시전 중
	Recovery  // 사용 후 후딜
};

/*
 * 소비 아이템 사용 및 시전 컴포넌트
 */

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WINDLESS_API UItemCastComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UItemCastComponent();


	/* 사용 */
	UFUNCTION(BlueprintCallable, Category = "Item")
	bool TryUseItem(int64 instanceUID, EBodyPart targetPart); // 아이템 사용을 시도하는 함수

	UFUNCTION(BlueprintCallable, Category = "Item")
	void CancelCast(bool bConsumeItem); // 아이템 시전을 취소하는 함수


	/* 상태 확인 */
	UFUNCTION(BlueprintPure, Category = "Item")
	bool IsCasting() const { return phase != EItemCastPhase::None; } // 아이템 시전 상태인지 확인하는 함수


	/* 델리게이트 */
	FOnItemCastStateChanged onCastStateChanged; // 아이템 시전 상태 변경 시 실행되는 델리게이트
	FOnItemUsed onItemUsed; // 아이템 사용 완료 시 실행되는 델리게이트

protected:
	virtual void BeginPlay() override;

private:
	/* 캐시 변수 */
	EBodyPart castingTargetPart = EBodyPart::EBP_None; // 시전 대상 부위
	EItemCastPhase phase = EItemCastPhase::None; // 현재 시전 단계
	int64 castingItemUID = 0; // 시전 중인 아이템 UID


	/* 컴포넌트 */
	UPROPERTY()
	TObjectPtr<UInventoryComponent> inventory = nullptr; // 소유 인벤토리

	UPROPERTY()
	TObjectPtr<UPlayerActionStateComponent> actionStates = nullptr; // 행동 상태 머신


	/* 사용 */
	bool ApplyItem(int64 instanceUID, EBodyPart targetPart); // 아이템 효과를 적용하는 함수
	void FinishCast(); // 아이템 시전을 완료하는 함수
	void EndRecovery(); // 후딜을 완료하는 함수
	void ResetCast(); // 시전 정보를 초기화하는 함수
	void HandleActionStateChanged(EActionState previous, EActionState next); // 상태 변경으로 아이템 시전 취소 시 실행되는 함수

	UPROPERTY(EditDefaultsOnly, Category = "Item|Cast", meta = (ClampMin = "0.0"))
	float recoveryTime = 0.4f; // 후딜 시간

	FTimerHandle castTimer; // 시전 타이머
	FTimerHandle recoveryTimer; // 후딜 타이머
};