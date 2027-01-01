#include "Items/WorldItemSubsystem.h"

void UWorldItemSubsystem::RecordRemaining(FName itemKey, int32 remaining)
{
	if (!itemKey.IsNone())
		record.remainingCounts.Add(itemKey, FMath::Max(0, remaining));
}

int32 UWorldItemSubsystem::GetRemaining(FName itemKey, int32 placedCount) const
{
	const int32* remaining = record.remainingCounts.Find(itemKey);
	return remaining ? FMath::Min(*remaining, placedCount) : placedCount;
}

void UWorldItemSubsystem::CollectRecord(FWorldItemProgressRecord& outRecord) const
{
	outRecord = record;
}

void UWorldItemSubsystem::ApplyRecord(const FWorldItemProgressRecord& inRecord)
{
	record = inRecord;
	onRecordApplied.Broadcast();
}

void UWorldItemSubsystem::ResetProgress()
{
	ApplyRecord(FWorldItemProgressRecord());
}

bool UWorldItemSubsystem::DoesSupportWorldType(const EWorldType::Type worldType) const
{
	return worldType == EWorldType::Game || worldType == EWorldType::PIE;
}