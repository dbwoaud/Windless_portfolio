#include "UI/SavePoint/LevelUpWidget.h"
#include "Components/PlayerProgressionComponent.h"
#include "Components/AttributeComponent.h"
#include "Components/BodyPartComponent.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "GameFramework/Pawn.h"
#include "UI/SavePoint/LevelUpText.h"

void ULevelUpWidget::RefreshDisplay()
{
	const APawn* player = GetPlayer();
	const UAttributeComponent* attributes = player ? player->FindComponentByClass<UAttributeComponent>() : nullptr;
	if (!attributes)
		return;

	const int32 level = attributes->GetCurrentLevel();

	/* 허물 */
	if (levelText)
		levelText->SetText(FText::AsNumber(level));

	if (nextLevelText)
		nextLevelText->SetText(FText::AsNumber(level + 1));

	/* 탈피석 */
	if (stoneText)
		stoneText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), attributes->GetMoltStones(), attributes->GetMoltCost())));

	if (stoneBar)
		stoneBar->SetPercent(attributes->GetMoltingExpPercent());

	if (moltButton)
		moltButton->SetIsEnabled(attributes->CanMolt());

	/* 스탯 변화 */
	if (statPreviewText)
	{
		WindlessLevelUpText::FLevelUpSource source;
		source.stamina = attributes->GetMaxStamina();
		source.attackPower = attributes->GetBaseAttackPower();
		source.willPower = attributes->GetWillPower();

		if (const UBodyPartComponent* bodyParts = player->FindComponentByClass<UBodyPartComponent>())
		{
			source.headHealth = bodyParts->GetPartMaxHealth(EBodyPart::EBP_Head);
			source.chestHealth = bodyParts->GetPartMaxHealth(EBodyPart::EBP_Chest);
			source.leftArmHealth = bodyParts->GetPartMaxHealth(EBodyPart::EBP_LeftArm);
			source.rightArmHealth = bodyParts->GetPartMaxHealth(EBodyPart::EBP_RightArm);
			source.leftLegHealth = bodyParts->GetPartMaxHealth(EBodyPart::EBP_LeftLeg);
			source.rightLegHealth = bodyParts->GetPartMaxHealth(EBodyPart::EBP_RightLeg);
		}

		statPreviewText->SetText(FText::FromString(FString::Join(WindlessLevelUpText::MakeStatLines(source), TEXT("\n"))));
	}

	/* 소지품 확장 */
	if (inventoryPreviewText)
		inventoryPreviewText->SetText(FText::FromString(WindlessLevelUpText::MakeInventoryLine(level)));
}

void ULevelUpWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (moltButton)
		moltButton->OnClicked.AddDynamic(this, &ULevelUpWidget::HandleMoltClicked);
}

void ULevelUpWidget::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshDisplay();
}

void ULevelUpWidget::HandleMoltClicked()
{
	APawn* player = GetPlayer();
	UPlayerProgressionComponent* progression = player ? player->FindComponentByClass<UPlayerProgressionComponent>() : nullptr;
	if (progression && progression->TryMolt())
		OnMoltSucceededBP();

	RefreshDisplay();
}

APawn* ULevelUpWidget::GetPlayer() const
{
	return GetOwningPlayerPawn();
}
