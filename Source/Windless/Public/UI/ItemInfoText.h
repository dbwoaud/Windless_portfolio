#pragma once

#include "CoreMinimal.h"
#include "Items/ItemTypes.h"

class UTexture2D;
class UInventoryComponent;
class UTextBlock;

namespace WindlessItemInfo
{
	/* 인벤토리 아이템의 현재 값 */
	struct FItemInfoSource
	{
		float durability = 0.f; // 현재 내구도
		int32 stackCount = 1; // 현재 수량
		float castTime = 0.f; // 혼돈 배율이 적용된 시전 시간
		int32 carryCount = 0; // 전체 소지 수량
		int32 carryLimit = 0; // 소지 한도
	};

	/* 화면에 표시할 아이템 정보 */
	struct FItemInfoView
	{
		FText name; // 이름
		FText category; // 분류, 등급, 크기
		FText stats; // 스테이터스
		FText description; // 설명문
		FLinearColor gradeColor = FLinearColor::White; // 등급 색
		UTexture2D* icon = nullptr; // 아이콘
	};


	/* 이름 변환 */
	WINDLESS_API FString GetCategoryName(EItemCategory category); // 분류 이름을 반환하는 함수
	WINDLESS_API FString GetGradeName(EItemGrade grade); // 등급 이름을 반환하는 함수


	/* 표시 내용 */
	WINDLESS_API FString MakeCategoryLine(const FItemData& data); // 분류, 등급, 크기 문구를 만드는 함수
	WINDLESS_API TArray<FString> MakeStatLines(const FItemData& data, const FItemInfoSource& source); // 스테이터스 문구를 줄 단위로 만드는 함수
	WINDLESS_API FItemInfoView MakeView(const FItemData& data, const FItemInfoSource& source); // 화면에 표시할 정보를 만드는 함수
	WINDLESS_API bool ReadView(const UInventoryComponent* inventory, int64 uid, FItemInfoView& outView); // 인벤토리에서 아이템을 읽어 표시할 정보를 만드는 함수


	/* 위젯 적용 */
	WINDLESS_API void ApplyTexts(UTextBlock* nameText, UTextBlock* categoryText, UTextBlock* statText, const FItemInfoView& view); // 이름, 분류, 스테이터스 문구를 적용하는 함수
}