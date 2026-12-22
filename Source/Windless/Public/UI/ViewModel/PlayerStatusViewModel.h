#pragma once

#include "CoreMinimal.h"
#include "UI/ViewModel/WindlessViewModel.h"
#include "Components/AttributeComponent.h"
#include "PlayerStatusViewModel.generated.h"

/* 플레이어 상태 뷰모델의 필드 */
enum class EPlayerStatusField : uint8
{
	Health, // 전체 생명력 비율
	Stamina, // 스태미나 비율
	StaminaLock, // 스태미나 잠금 비율
	Chaos, // 혼돈 게이지 비율
	ChaosState, // 혼돈 단계
	MoltStones, // 탈피석 개수
	HudVisible, // HUD 표시 여부
	Count
};

UCLASS()
class WINDLESS_API UPlayerStatusViewModel : public UWindlessViewModel
{
	GENERATED_BODY()

public:
	/* 필드 설정 */
	void SetHealthPercent(float percent); // 전체 생명력 비율을 설정하는 함수
	void SetStaminaPercent(float percent); // 스태미나 비율을 설정하는 함수
	void SetStaminaLockRatio(float ratio); // 스태미나 잠금 비율을 설정하는 함수
	void SetChaosPercent(float percent); // 혼돈 게이지 비율을 설정하는 함수
	void SetChaosState(EChaosState state); // 혼돈 단계를 설정하는 함수
	void SetMoltStones(int32 count); // 탈피석 개수를 설정하는 함수
	void SetHudVisible(bool bVisible); // HUD 표시 여부를 설정하는 함수


	/* 표시용 변환 */
	FLinearColor GetChaosColor() const; // 혼돈 단계에 따른 게이지 색을 반환하는 함수
	FText GetMoltStonesText() const; // 탈피석 개수 텍스트를 반환하는 함수
	float GetHudOpacity() const; // HUD 불투명도를 반환하는 함수

protected:
	virtual uint8 GetFieldCount() const override { return static_cast<uint8>(EPlayerStatusField::Count); }

private:
	/* 필드 설정 */
	float healthPercent = 1.f; // 전체 생명력 비율
	float staminaPercent = 1.f; // 스태미나 비율
	float staminaLockRatio = 0.f; // 스태미나 잠금 비율
	float chaosPercent = 0.5f; // 혼돈 게이지 비율
	EChaosState chaosState = EChaosState::ECS_Neutral; // 혼돈 단계
	int32 moltStones = 0; // 탈피석 개수
	bool bHudVisible = true; // HUD 표시 여부

public:
	/* 변수의 Getter 함수 */
	FORCEINLINE float GetHealthPercent() const { return healthPercent; }
	FORCEINLINE float GetStaminaPercent() const { return staminaPercent; }
	FORCEINLINE float GetStaminaLockRatio() const { return staminaLockRatio; }
	FORCEINLINE float GetChaosPercent() const { return chaosPercent; }
	FORCEINLINE EChaosState GetChaosState() const { return chaosState; }
	FORCEINLINE int32 GetMoltStones() const { return moltStones; }
	FORCEINLINE bool IsHudVisible() const { return bHudVisible; }
};