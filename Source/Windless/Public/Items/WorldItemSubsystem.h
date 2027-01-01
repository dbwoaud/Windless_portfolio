#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Items/WorldItemTypes.h"
#include "WorldItemSubsystem.generated.h"

UCLASS()
class WINDLESS_API UWorldItemSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	/* 획득 기록 */
	void RecordRemaining(FName itemKey, int32 remaining); // 배치 아이템의 남은 수량을 기록하는 함수
	int32 GetRemaining(FName itemKey, int32 placedCount) const; // 배치 아이템의 남은 수량을 반환하는 함수


	/* 세이브 */
	void CollectRecord(FWorldItemProgressRecord& outRecord) const; // 저장용 레코드를 수집하는 함수
	void ApplyRecord(const FWorldItemProgressRecord& inRecord); // 불러온 레코드를 적용하는 함수
	void ResetProgress(); // 획득 기록을 초기화하는 함수


	/* 델리게이트 */
	FSimpleMulticastDelegate onRecordApplied; // 레코드가 바뀌었을 때 실행되는 델리게이트

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type worldType) const override;

private:
	/* 캐시 변수 */
	FWorldItemProgressRecord record; // 현재 획득 기록
};