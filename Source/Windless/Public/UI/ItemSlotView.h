#pragma once

#include "CoreMinimal.h"
#include "Items/ItemTypes.h"

class UImage;
class UProgressBar;
class UTexture2D;
class UWidget;
class UUserWidget;
class UInventoryComponent;

namespace WindlessItemSlot
{
	/* 인벤토리 아이템의 현재 값 */
	struct FItemSlotSource
	{
		int32 stackCount = 1; // 현재 수량
		float durability = 0.f; // 현재 내구도
		bool bRotated = false; // 회전 여부
		int32 carryCount = 0; // 전체 소지 수량
		int32 carryLimit = 0; // 소지 한도
	};

	/* 슬롯 내용 */
	struct FItemSlotView
	{
		bool bHasItem = false; // 아이템이 있는지 여부
		UTexture2D* icon = nullptr; // 아이콘
		FText label; // 이름
		float iconAngle = 0.f; // 아이콘 회전 각도

		int32 stackCount = 0; // 현재 수량
		FText gridQuantity; // 가방 칸의 수량
		bool bCarryLimitReached = false; // 소지 한도 도달 여부

		bool bHasDurability = false; // 내구도가 있는 아이템인지 여부
		float durabilityPercent = 0.f; // 내구도 비율
		bool bBroken = false; // 파손 여부
	};


	/* 표시 내용 */
	WINDLESS_API FText MakeGridQuantity(int32 stackCount, int32 carryCount, int32 carryLimit); // 가방 칸의 수량 문구를 만드는 함수
	WINDLESS_API FItemSlotView MakeView(const FItemData& data, const FItemSlotSource& source); // 슬롯에 표시할 내용을 만드는 함수
	WINDLESS_API FItemSlotView ReadView(const UInventoryComponent* inventory, int64 uid); // 인벤토리에서 아이템을 읽어 표시할 내용을 만드는 함수


	/* 위젯 적용 */
	WINDLESS_API void ApplyIcon(UUserWidget* owner, UImage* icon, const FItemSlotView& view); // 아이콘을 적용하는 함수
	WINDLESS_API UWidget* MakeDragVisual(UObject* outer, const UInventoryComponent* inventory, int64 uid, float cellSize); // 드래그 이미지를 만드는 함수
	WINDLESS_API void ApplyDurability(UProgressBar* bar, const FItemSlotView& view); // 내구도 바를 적용하는 함수
}