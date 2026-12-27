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

struct FStatusGauge
{
	float current = 0.f; // 현재 게이지 값
	float minimum = 0.f; // 최소 게이지 값
	float maximum = 0.f; // 최대 게이지 값

	float GetPercent(float emptyValue = 0.f) const // 현재 게이지의 비율을 반환하는 함수
	{
		const float range = maximum - minimum;
		return range > 0.f ? (current - minimum) / range : emptyValue;
	}

	FText GetText() const // 게이지용 텍스트를 반환하는 함수
	{
		return FText::FromString(FString::Printf(TEXT("%.0f/%.0f"), current, maximum));
	}

	bool operator==(const FStatusGauge& other) const
	{
		return current == other.current && minimum == other.minimum && maximum == other.maximum;
	}
};


UCLASS()
class WINDLESS_API UPlayerStatusViewModel : public UWindlessViewModel
{
	GENERATED_BODY()

public:
	/* 필드 설정 */
	void SetHealthPercent(float percent); // 전체 생명력 비율을 설정하는 함수
	void SetStamina(const FStatusGauge& gauge); // 스태미나를 설정하는 함수
	void SetStaminaLockRatio(float ratio); // 스태미나 잠금 비율을 설정하는 함수
	void SetChaos(const FStatusGauge& gauge); // 혼돈 게이지를 설정하는 함수
	void SetChaosState(EChaosState state); // 혼돈 단계를 설정하는 함수
	void SetMoltStones(int32 count); // 탈피석 개수를 설정하는 함수
	void SetHudVisible(bool bVisible); // HUD 표시 여부를 설정하는 함수


	/* 표시용 변환 */
	FText GetHealthText() const; // 생명력 텍스트를 반환하는 함수
	FLinearColor GetChaosColor() const; // 혼돈 단계에 따른 게이지 색을 반환하는 함수
	FText GetMoltStonesText() const; // 탈피석 개수 텍스트를 반환하는 함수

protected:
	virtual uint8 GetFieldCount() const override { return static_cast<uint8>(EPlayerStatusField::Count); }

private:
	/* 필드 설정 */
	float healthPercent = 1.f; // 전체 생명력 비율
	FStatusGauge stamina = { 1.f, 0.f, 1.f }; // 스태미나
	float staminaLockRatio = 0.f; // 스태미나 잠금 비율
	FStatusGauge chaos = { 0.f, -100.f, 100.f }; // 혼돈 게이지
	EChaosState chaosState = EChaosState::ECS_Neutral; // 혼돈 단계
	int32 moltStones = 0; // 탈피석 개수
	bool bHudVisible = true; // HUD 표시 여부

public:
	/* 변수의 Getter 함수 */
	FORCEINLINE float GetHealthPercent() const { return healthPercent; }
	FORCEINLINE const FStatusGauge& GetStamina() const { return stamina; }
	FORCEINLINE float GetStaminaPercent() const { return stamina.GetPercent(); }
	FORCEINLINE float GetStaminaLockRatio() const { return staminaLockRatio; }
	FORCEINLINE const FStatusGauge& GetChaos() const { return chaos; }
	FORCEINLINE float GetChaosPercent() const { return chaos.GetPercent(0.5f); }
	FORCEINLINE EChaosState GetChaosState() const { return chaosState; }
	FORCEINLINE int32 GetMoltStones() const { return moltStones; }
	FORCEINLINE bool IsHudVisible() const { return bHudVisible; }
};