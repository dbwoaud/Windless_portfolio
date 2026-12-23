#pragma once

#include "CoreMinimal.h"
#include "UI/ViewModel/WindlessViewModel.h"
#include "Items/QuickSlotTypes.h"
#include "QuickSlotViewModel.generated.h"

class UTexture2D;

/* 퀵슬롯 컨텐츠 */
USTRUCT()
struct FQuickSlotContent
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UTexture2D> icon = nullptr; // 등록 아이템 아이콘

	UPROPERTY()
	int32 count = 0; // 등록 아이템 수량

	bool operator==(const FQuickSlotContent& other) const
	{
		return icon == other.icon && count == other.count;
	}

	bool operator!=(const FQuickSlotContent& other) const { return !(*this == other); }
};

/* 퀵슬롯 필드 종류 */
enum class EQuickSlotFieldKind : uint8
{
	Content, // 아이콘과 수량
	Cooldown, // 재사용 대기 비율
	Selected, // 선택 여부
	Count
};

UCLASS()
class WINDLESS_API UQuickSlotViewModel : public UWindlessViewModel
{
	GENERATED_BODY()

public:
	UQuickSlotViewModel();


	/* 필드 설정 */
	void SetContent(EQuickSlot quickSlot, UTexture2D* icon, int32 count); // 칸의 아이콘과 수량을 설정하는 함수
	void SetCooldownRatio(EQuickSlot quickSlot, float ratio); // 칸의 재사용 대기 비율을 설정하는 함수
	void SetSelectedSlot(EQuickSlot quickSlot); // 선택된 칸을 설정하는 함수


	/* 필드 조회 */
	const FQuickSlotContent& GetContent(EQuickSlot quickSlot) const; // 칸의 아이콘과 수량을 반환하는 함수
	float GetCooldownRatio(EQuickSlot quickSlot) const; // 칸의 재사용 대기 비율을 반환하는 함수
	bool IsSelected(EQuickSlot quickSlot) const; // 칸이 선택되었는지 확인하는 함수


	/* 필드 변환 */
	static int32 GetSlotIndex(EQuickSlot quickSlot); // 칸의 순서를 반환하는 함수
	static uint8 MakeField(EQuickSlotFieldKind kind, int32 slotIndex); // 필드 번호를 만드는 함수
	static EQuickSlotFieldKind GetFieldKind(uint8 field); // 필드 번호에서 종류를 구하는 함수
	static EQuickSlot GetFieldSlot(uint8 field); // 필드 번호에서 칸을 구하는 함수

protected:
	virtual uint8 GetFieldCount() const override { return MakeField(EQuickSlotFieldKind::Count, 0); }

private:
	/* 필드 설정 */
	static constexpr int32 SlotCount = static_cast<int32>(EQuickSlot::EQS_MAX) - static_cast<int32>(EQuickSlot::EQS_Recovery); // 칸 개수

	UPROPERTY()
	TArray<FQuickSlotContent> contents; // 칸별 등록 내용

	float cooldownRatios[SlotCount] = {}; // 칸별 재사용 대기 비율
	bool selected[SlotCount] = {}; // 칸별 선택 여부
};