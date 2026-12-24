#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BossHealthBarWidget.generated.h"

class UProgressBar;
class UTextBlock;
class UBossStatusViewModel;

UCLASS()
class WINDLESS_API UBossHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/* 뷰모델 */
	void BindBossStatusViewModel(UBossStatusViewModel* viewModel); // 보스 상태 뷰모델을 할당하는 함수

protected:
	virtual void NativeConstruct() override;


	/* 캐시 변수 */
	UPROPERTY()
	TObjectPtr<UBossStatusViewModel> bossStatusViewModel = nullptr; // 보스 상태 뷰모델


	/* 바인딩 위젯 */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> bossHealthBar; // 보스 체력 바

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> bossNameText; // 보스 이름


	/* 뷰모델 */
	void HandleBossStatusChanged(uint8 field); // 보스 상태 필드 변경을 처리하는 함수


	/* 델리게이트 */
	FDelegateHandle bossStatusChangedHandle; // 보스 상태 변경 시 실행되는 델리게이트
};