#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "WindlessHUD.generated.h"

class UWindlessOverlay;
class UBossStatusViewModel;

UCLASS()
class WINDLESS_API AWindlessHUD : public AHUD
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	/* 뷰모델 */
	UPROPERTY()
	TObjectPtr<UBossStatusViewModel> bossStatusViewModel = nullptr; // 보스 상태 뷰모델


	/* 보스 */
	void BindBossEncounter(); // 보스 전투 서브시스템을 구독하는 함수
	void RefreshBossStatus(); // 현재 보스의 상태를 뷰모델에 반영하는 함수


	/* 오버레이 */
	UPROPERTY(EditDefaultsOnly, Category = Windless)
	TSubclassOf<UWindlessOverlay> windlessOverlayClass; // 오버레이 위젯 클래스 

	UPROPERTY()
	TObjectPtr<UWindlessOverlay> windlessOverlay = nullptr; // 오버레이 위젯 인스턴스

public:
	/* 변수의 Getter 함수 */
	FORCEINLINE UWindlessOverlay* GetWindlessOverlay() const { return windlessOverlay; }
};
