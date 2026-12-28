#pragma once

#include "CoreMinimal.h"
#include "UI/ViewModel/WindlessViewModel.h"
#include "Items/Crafts/CraftTypes.h"
#include "CraftViewModel.generated.h"

enum class ECraftField : uint8
{
	Recipes, // 레시피 목록
	Selection, // 고른 레시피
	Count, // 제작 수량과 제작 가능 여부
	Count_MAX
};

UCLASS()
class WINDLESS_API UCraftViewModel : public UWindlessViewModel
{
	GENERATED_BODY()

public:
	/* 필드 설정 */
	void SetCategory(ECraftCategory newCategory); // 레시피 분류를 설정하는 함수
	void SetEntries(const TArray<FCraftRecipeEntry>& newEntries); // 레시피 목록을 설정하는 함수
	void SelectRecipe(FName recipeId); // 레시피를 선택하는 함수
	void SetCraftCount(int32 count); // 제작 수량을 설정하는 함수


	/* 조회 */
	const FCraftRecipeEntry* GetSelectedEntry() const; // 선택된 레시피 목록을 반환하는 함수
	int32 GetMaxCount() const; // 고를 수 있는 최대 수량을 반환하는 함수
	bool CanCraft() const; // 현재 수량으로 제작할 수 있는지 확인하는 함수


	/* 표시용 변환 */
	FText GetCountText() const; // 수량 텍스트를 반환하는 함수
	FText GetBlockReasonText() const; // 제작 불가 이유를 반환하는 함수

protected:
	virtual uint8 GetFieldCount() const override { return static_cast<uint8>(ECraftField::Count_MAX); }

private:
	/* 캐시 변수 */
	TArray<FCraftRecipeEntry> entries; // 현재 레시피 분류의 목록
	ECraftCategory category = ECraftCategory::ECC_Consumable; // 현재 레시피 분류
	FName selectedRecipeId = NAME_None; // 선택된 레시피
	int32 craftCount = 1; // 제작 수량


	/* 콜백 함수 */
	void NotifyField(ECraftField field) const; // 필드 변경을 알리는 함수


public:
	/* 변수의 Getter 함수 */
	FORCEINLINE const TArray<FCraftRecipeEntry>& GetEntries() const { return entries; }
	FORCEINLINE ECraftCategory GetCategory() const { return category; }
	FORCEINLINE FName GetSelectedRecipeId() const { return selectedRecipeId; }
	FORCEINLINE int32 GetCraftCount() const { return craftCount; }
};