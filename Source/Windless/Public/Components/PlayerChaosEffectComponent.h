#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerChaosEffectComponent.generated.h"

class APlayerController;
class UAttributeComponent;
class UCameraComponent;
class UCameraShakeBase;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class USoundBase;
class UTargetingComponent;
enum class EChaosState : uint8;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WINDLESS_API UPlayerChaosEffectComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerChaosEffectComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	/* 초기화 함수 */
	void Initialize(UCameraComponent* camera); // 플레이어 혼돈 효과를 초기화하는 함수

private:
	/* 캐시 변수 */
	APlayerController* GetPlayerController() const; // 소유자의 플레이어 컨트롤러를 반환하는 함수

	UPROPERTY()
	TObjectPtr<UAttributeComponent> attributes = nullptr; // 소유자의 속성 컴포넌트

	UPROPERTY()
	TObjectPtr<UTargetingComponent> targeting = nullptr; // 소유자의 락온 컴포넌트


	/* 혼돈 단계 */
	UFUNCTION()
	void HandleChaosStateChanged(EChaosState newState); // 혼돈 단계 변경 시 실행되는 함수


	/* 시야 연출 */
	void CreateVignette(UCameraComponent* camera); // 시야 가림 머터리얼을 카메라에 추가하는 함수
	void RefreshWobbleShake(bool bShouldWobble); // 화면 일렁임을 켜고 끄는 함수

	UPROPERTY(EditAnywhere, Category = "Chaos|Vignette")
	TObjectPtr<UMaterialInterface> vignetteMaterial = nullptr; // 시야 가림 머터리얼

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> vignetteMID = nullptr; // 시야 가림 머터리얼 인스턴스

	UPROPERTY(EditAnywhere, Category = "Chaos|Shake")
	TSubclassOf<UCameraShakeBase> chaosWobbleShakeClass; // 붕괴3 화면 일렁임 셰이크

	UPROPERTY(EditAnywhere, Category = "Chaos|Shake", meta = (ClampMin = "0.0"))
	float chaosWobbleShakeScale = 1.f; // 붕괴3 화면 일렁임 강도

	bool bWobbleActive = false; // 화면 일렁임 재생 여부


	/* 락온 방해 */
	void UpdateLockOnNoise(float DeltaTime); // 락온 중 주기적으로 카메라를 흔드는 함수
	void UpdateForcedUnlock(float DeltaTime); // 붕괴2에서 일정 확률로 락온을 해제하는 함수

	UPROPERTY(EditAnywhere, Category = "Chaos|LockOn")
	TSubclassOf<UCameraShakeBase> lockOnNoiseShakeClass; // 락온 카메라 노이즈 셰이크

	UPROPERTY(EditAnywhere, Category = "Chaos|LockOn")
	TObjectPtr<USoundBase> lockOnForcedBreakSound = nullptr; // 붕괴2 강제 해제 시 이명 사운드

	float lockOnNoiseTimer = 0.f; // 락온 카메라 노이즈 누적 시간
	float forcedUnlockTimer = 0.f; // 붕괴2 강제 락온 해제 누적 시간
};