#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerInventoryUIComponent.generated.h"

class APlayerController;
class UEnhancedInputComponent;
class UInventoryComponent;
class UInventoryWidget;
class UWindlessInputConfig;

DECLARE_DELEGATE_RetVal(bool, FInventoryUIToggleQuery);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnInventoryUIToggled, bool);

/*
 * 플레이어 가방 창 및 창고 UI 컴포넌트
 */

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WINDLESS_API UPlayerInventoryUIComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerInventoryUIComponent();


	/* 입력 */
	void BindInventoryUIInputs(UEnhancedInputComponent* enhancedInput, const UWindlessInputConfig& input); // 가방 여닫기 입력을 바인딩하는 함수


	/* 가방 창 */
	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool IsOpen() const; // 가방 창이 열려 있는지 확인하는 함수

	void Toggle(); // 가방 창을 토글하는 함수
	void Open(UInventoryComponent* storageInventory = nullptr); // 가방 창을 여는 함수
	void Close(); // 가방 창을 닫는 함수


	/* 창고 */
	void ToggleStorage(UInventoryComponent* storageInventory); // 창고 창을 토글하는 함수


	/* 델리게이트 */
	FInventoryUIToggleQuery canToggleQuery; // 가방 여닫기 가능 여부를 확인하는 델리게이트
	FOnInventoryUIToggled onToggled; // 가방 여닫기 시 호출되는 델리게이트

private:
	/* 캐시 변수 */
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UInventoryWidget> inventoryWidgetClass; // 가방 위젯 클래스

	UPROPERTY()
	TObjectPtr<UInventoryWidget> inventoryWidget = nullptr; // 현재 가방 위젯 인스턴스

	APlayerController* GetOwnerController() const; // 플레이어 컨트롤러를 반환하는 함수
};