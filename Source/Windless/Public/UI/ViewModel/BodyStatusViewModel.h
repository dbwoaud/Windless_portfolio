#pragma once

#include "CoreMinimal.h"
#include "UI/ViewModel/WindlessViewModel.h"
#include "Characters/BodyPartTypes.h"
#include "BodyStatusViewModel.generated.h"

/* 부위 상태 */
struct FBodyPartView
{
	float health = 0.f; // 부위 현재 체력
	float maxHealth = 0.f; // 부위 최대 체력
	bool bInjured = false; // 부위 부상/출혈 여부
	bool bDisabled = false; // 부위 파괴 여부

	bool operator==(const FBodyPartView& other) const
	{
		return health == other.health && maxHealth == other.maxHealth
			&& bInjured == other.bInjured && bDisabled == other.bDisabled;
	}

	bool operator!=(const FBodyPartView& other) const { return !(*this == other); }
};

/* 부위 상태 필드 */
enum class EBodyStatusField : uint8
{
	Head, // 머리
	Chest, // 몸통
	LeftArm, // 왼팔
	RightArm, // 오른팔
	LeftLeg, // 왼다리
	RightLeg, // 오른다리
	PanelVisible, // 부위 상태창 표시 여부
	Count
};

UCLASS()
class WINDLESS_API UBodyStatusViewModel : public UWindlessViewModel
{
	GENERATED_BODY()

public:
	/* 필드 설정 */
	void SetPart(EBodyPart part, const FBodyPartView& view); // 부위 표시 상태를 설정하는 함수
	void SetPanelVisible(bool bVisible); // 부위 상태창 표시 여부를 설정하는 함수


	/* 필드 조회 */
	const FBodyPartView& GetPart(EBodyPart part) const; // 부위 표시 상태를 반환하는 함수


	/* 필드 변환 */
	static bool TryGetPartField(EBodyPart part, EBodyStatusField& outField); // 부위에 대응하는 필드를 찾는 함수
	static EBodyPart GetFieldPart(EBodyStatusField field); // 필드에 대응하는 부위를 반환하는 함수


	/* 표시용 변환 */
	static float GetHealthPercent(const FBodyPartView& view); // 퍼센트 단위 체력 비율을 반환하는 함수
	static FLinearColor GetHealthBarColor(const FBodyPartView& view); // 부위 상태에 따른 바 색을 반환하는 함수
	static FText GetHealthText(const FBodyPartView& view); // 체력 텍스트를 반환하는 함수

protected:
	virtual uint8 GetFieldCount() const override { return static_cast<uint8>(EBodyStatusField::Count); }

private:
	/* 필드 설정 */
	static constexpr int32 PartCount = static_cast<int32>(EBodyStatusField::PanelVisible); // 부위 개수
	FBodyPartView parts[PartCount]; // 부위별 표시 상태
	bool bPanelVisible = false; // 부위 상태창 표시 여부

public:
	/* 변수의 Getter 함수 */
	FORCEINLINE bool IsPanelVisible() const { return bPanelVisible; }
};