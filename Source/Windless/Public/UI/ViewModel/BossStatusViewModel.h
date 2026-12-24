#pragma once

#include "CoreMinimal.h"
#include "UI/ViewModel/WindlessViewModel.h"
#include "BossStatusViewModel.generated.h"

/* 보스 상태 필드 */
enum class EBossStatusField : uint8
{
	Name, // 보스 이름
	Health, // 보스 체력 비율
	Visible, // 보스 체력 바 표시 여부
	Count
};

UCLASS()
class WINDLESS_API UBossStatusViewModel : public UWindlessViewModel
{
	GENERATED_BODY()

public:
	/* 필드 설정 */
	void SetBossName(const FText& name); // 보스 이름을 설정하는 함수
	void SetHealthPercent(float percent); // 보스 체력 비율을 설정하는 함수
	void SetVisible(bool bInVisible); // 보스 체력 바 표시 여부를 설정하는 함수


protected:
	virtual uint8 GetFieldCount() const override { return static_cast<uint8>(EBossStatusField::Count); }


private:
	/* 필드 설정 */
	FText bossName; // 보스 이름
	float healthPercent = 1.f; // 보스 체력 비율
	bool bVisible = false; // 보스 체력 바 표시 여부


public:
	/* 변수의 Getter 함수 */
	FORCEINLINE const FText& GetBossName() const { return bossName; }
	FORCEINLINE float GetHealthPercent() const { return healthPercent; }
	FORCEINLINE bool IsVisible() const { return bVisible; }


};