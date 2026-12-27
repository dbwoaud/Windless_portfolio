#include "UI/SavePoint/LevelUpText.h"
#include "Characters/LevelUpTypes.h"

TArray<FString> WindlessLevelUpText::MakeStatLines(const FLevelUpSource& source)
{
	struct FStatRow
	{
		const TCHAR* label; // 스탯 이름
		float current; // 현재 값
		float gain; // 탈피 시 증가량
	};

	const FStatRow rows[] = {
		{ TEXT("머리 체력"), source.headHealth, WindlessLevelUp::HeadHealthPerLevel },
		{ TEXT("가슴 체력"), source.chestHealth, WindlessLevelUp::ChestHealthPerLevel },
		{ TEXT("왼팔 체력"), source.leftArmHealth, WindlessLevelUp::LimbHealthPerLevel },
		{ TEXT("오른팔 체력"), source.rightArmHealth, WindlessLevelUp::LimbHealthPerLevel },
		{ TEXT("왼다리 체력"), source.leftLegHealth, WindlessLevelUp::LimbHealthPerLevel },
		{ TEXT("오른다리 체력"), source.rightLegHealth, WindlessLevelUp::LimbHealthPerLevel },
		{ TEXT("스태미나"), source.stamina, WindlessLevelUp::StaminaPerLevel },
		{ TEXT("공격력"), source.attackPower, WindlessLevelUp::AttackPowerPerLevel },
		{ TEXT("정신력"), source.willPower, WindlessLevelUp::WillPowerPerLevel }
	};

	TArray<FString> lines;
	for (const FStatRow& row : rows)
		lines.Add(FString::Printf(TEXT("%s\t%.0f -> %.0f"), row.label, row.current, row.current + row.gain));

	return lines;
}

FString WindlessLevelUpText::MakeInventoryLine(int32 level)
{
	int32 currentWidth = 0, currentHeight = 0, nextWidth = 0, nextHeight = 0;
	WindlessLevelUp::GetInventorySizeForLevel(level, currentWidth, currentHeight);
	WindlessLevelUp::GetInventorySizeForLevel(level + 1, nextWidth, nextHeight);

	if (currentWidth == nextWidth && currentHeight == nextHeight)
		return FString();

	return FString::Printf(TEXT("소지품 %dx%d -> %dx%d"), currentWidth, currentHeight, nextWidth, nextHeight);
}