#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "WindlessViewModel.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnViewModelFieldChanged, uint8);

UCLASS(Abstract)
class WINDLESS_API UWindlessViewModel : public UObject
{
	GENERATED_BODY()

public:
	/* 필드 변경 */
	void BroadcastAll() const; // 모든 필드 변경을 알리는 함수


	/* 구독 */
	template<typename TViewModel, typename TView>
	static void Rebind(TObjectPtr<TViewModel>& current, TViewModel* next, FDelegateHandle& handle,
		TView* view, void (TView::* handler)(uint8)) // 이전 구독을 해제하고 새 뷰모델을 구독하는 함수
	{
		if (current)
			current->onFieldChanged.Remove(handle);

		current = next;
		handle.Reset();
		if (!current)
			return;

		handle = current->onFieldChanged.AddUObject(view, handler);
		current->BroadcastAll();
	}


	/* 델리게이트 */
	FOnViewModelFieldChanged onFieldChanged; // 필드 값 변경 시 실행되는 델리게이트

protected:
	/* 필드 */
	virtual uint8 GetFieldCount() const PURE_VIRTUAL(UWindlessViewModel::GetFieldCount, return 0;); // 필드 개수를 반환하는 함수

	template<typename TValue, typename TField>
	bool SetField(TValue& field, const TValue& newValue, TField fieldId) // 필드 값을 설정하는 함수
	{
		if (field == newValue)
			return false;

		field = newValue;
		onFieldChanged.Broadcast(static_cast<uint8>(fieldId));
		return true;
	}
};