#pragma once

#include "CoreMinimal.h"
#include "UI/ViewModel/WindlessViewModel.h"
#include "Items/Repairs/RepairTypes.h"
#include "RepairViewModel.generated.h"

/* 수리 화면 필드 */
enum class ERepairField : uint8
{
	Tools, // 수리도구 목록
	Targets, // 수리 대상 목록
	Selection, // 선택된 수리도구
	Count
};

UCLASS()
class WINDLESS_API URepairViewModel : public UWindlessViewModel
{
	GENERATED_BODY()

public:
	/* 필드 설정 */
	void SetEntries(const TArray<FRepairToolEntry>& newTools, const TArray<FRepairTargetEntry>& newTargets); // 수리 도구와 대상을 설정하는 함수
	void SelectTool(int64 toolUID); // 수리도구를 선택하는 함수


	/* 조회 */
	const FRepairToolEntry* GetSelectedTool() const; // 선택된 수리도구를 반환하는 함수
	bool CanRepair(int64 targetUID) const; // 선택된 도구로 수리할 수 있는지 확인하는 함수


	/* 표시용 변환 */
	FText GetSelectedToolText() const; // 선택된 도구의 요약 텍스트를 반환하는 함수
	static FText GetAmountText(float current, float maximum); // 수량 텍스트를 반환하는 함수

protected:
	virtual uint8 GetFieldCount() const override { return static_cast<uint8>(ERepairField::Count); }

private:
	/* 캐시 변수 */
	TArray<FRepairToolEntry> tools; // 수리도구 목록
	TArray<FRepairTargetEntry> targets; // 수리 대상 목록
	int64 selectedToolUID = 0; // 선택된 수리도구

public:
	/* 변수의 Getter 함수 */
	FORCEINLINE const TArray<FRepairToolEntry>& GetTools() const { return tools; }
	FORCEINLINE const TArray<FRepairTargetEntry>& GetTargets() const { return targets; }
	FORCEINLINE int64 GetSelectedToolUID() const { return selectedToolUID; }
};