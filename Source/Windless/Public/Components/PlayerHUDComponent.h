#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Characters/BodyPartTypes.h"
#include "Items/QuickSlotTypes.h"
#include "PlayerHUDComponent.generated.h"

class APlayerController;
class UPlayerStatusViewModel;
class UBodyStatusViewModel;
class UQuickSlotViewModel;
class UAttributeComponent;
class UBodyPartComponent;
class UInventoryComponent;
class UQuickSlotComponent;
enum class EChaosState : uint8;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WINDLESS_API UPlayerHUDComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerHUDComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	
	/* 초기화 */
	void Initialize(APlayerController* playerController); // 오버레이를 초기화하는 함수


	/* 부위 시스템 */
	void ToggleBodyStatus(); // 부위 상태창을 토글하는 함수

protected:
	virtual void BeginPlay() override;

private:
	/* 캐시 변수 */
	UPROPERTY()
	TObjectPtr<UAttributeComponent> attributes = nullptr; // 속성 컴포넌트

	UPROPERTY()
	TObjectPtr<UBodyPartComponent> bodyParts = nullptr; // 부위 컴포넌트

	UPROPERTY()
	TObjectPtr<UInventoryComponent> inventory = nullptr; // 인벤토리 컴포넌트

	UPROPERTY()
	TObjectPtr<UQuickSlotComponent> quickSlots = nullptr; // 퀵슬롯 컴포넌트

	UPROPERTY()
	TObjectPtr<UPlayerStatusViewModel> statusViewModel = nullptr; // 플레이어 상태 뷰모델

	UPROPERTY()
	TObjectPtr<UBodyStatusViewModel> bodyStatusViewModel = nullptr; // 부위 상태 뷰모델

	UPROPERTY()
	TObjectPtr<UQuickSlotViewModel> quickSlotViewModel = nullptr; // 퀵슬롯 뷰모델

	/* 이벤트 핸들러 */
	UFUNCTION()
	void HandleBodyPartChanged(EBodyPart part, float healthPercent, bool bInjured, bool bDisabled); // 부위 상태와 전체 체력 바를 갱신하는 함수

	UFUNCTION()
	void HandleChaosStateChanged(EChaosState newState); // 혼돈 상태를 갱신하는 함수

	UFUNCTION()
	void HandleMoltingChanged(int32 newLevel, float expPercent); // 탈피석 표시를 갱신하는 함수

	UFUNCTION()
	void HandleQuickSlotChanged(EQuickSlot quickSlot); // 퀵슬롯 등록을 갱신하는 함수

	UFUNCTION()
	void HandleQuickSlotHighlightChanged(EQuickSlot quickSlot); // 퀵슬롯 선택 하이라이트를 갱신하는 함수

	UFUNCTION()
	void HandleMaintenanceStateChanged(bool bInMaintenance); // 정비 상태를 갱신하는 함수


	/* UI 갱신 */
	void RefreshStatus(); // 현재 플레이어의 모든 상태를 갱신하는 함수
	void RefreshGauges(); // 스태미나, 혼돈, 퀵슬롯 쿨타임 게이지를 갱신하는 함수
	void RefreshQuickSlots(); // 퀵슬롯 HUD 전체를 갱신하는 함수
	
public:
	/* 변수 Getter 함수 */
	FORCEINLINE UPlayerStatusViewModel* GetStatusViewModel() const { return statusViewModel; }
	FORCEINLINE UBodyStatusViewModel* GetBodyStatusViewModel() const { return bodyStatusViewModel; }
};