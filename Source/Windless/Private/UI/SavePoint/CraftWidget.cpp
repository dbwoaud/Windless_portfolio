#include "UI/SavePoint/CraftWidget.h"
#include "Components/CraftingComponent.h"
#include "Components/PanelWidget.h"
#include "Components/PanelSlot.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/Slider.h"
#include "GameFramework/Pawn.h"
#include "UI/SavePoint/CraftRecipeRowWidget.h"
#include "UI/ViewModel/CraftViewModel.h"

void UCraftWidget::RefreshDisplay()
{
	const UCraftingComponent* crafting = GetCrafting();
	if (crafting && craftViewModel)
		craftViewModel->SetEntries(crafting->GetRecipeEntries(craftViewModel->GetCategory()));
}

void UCraftWidget::SetCategory(ECraftCategory newCategory)
{
	if (craftViewModel)
		craftViewModel->SetCategory(newCategory);

	RefreshDisplay();
}

void UCraftWidget::SelectRecipe(FName recipeId)
{
	if (craftViewModel)
		craftViewModel->SelectRecipe(recipeId);
}

void UCraftWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	craftViewModel = NewObject<UCraftViewModel>(this);
	craftViewModel->onFieldChanged.AddUObject(this, &UCraftWidget::HandleCraftFieldChanged);

	if (craftButton)
		craftButton->OnClicked.AddDynamic(this, &UCraftWidget::HandleCraftClicked);

	if (countSlider)
		countSlider->OnValueChanged.AddDynamic(this, &UCraftWidget::HandleSliderChanged);

	if (tabConsumableButton)
		tabConsumableButton->OnClicked.AddDynamic(this, &UCraftWidget::HandleTabConsumable);

	if (tabEquipmentButton)
		tabEquipmentButton->OnClicked.AddDynamic(this, &UCraftWidget::HandleTabEquipment);

	if (tabToolButton) 
		tabToolButton->OnClicked.AddDynamic(this, &UCraftWidget::HandleTabTool);

	if (tabFacilityButton)
		tabFacilityButton->OnClicked.AddDynamic(this, &UCraftWidget::HandleTabFacility);
}

void UCraftWidget::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshDisplay();
}

void UCraftWidget::RebuildList()
{
	if (!recipeList || !craftViewModel)
		return;

	recipeList->ClearChildren();
	rows.Reset();

	if (!recipeRowClass)
		return;

	const TArray<FCraftRecipeEntry>& entries = craftViewModel->GetEntries();
	for (const FCraftRecipeEntry& entry : entries)
	{
		UCraftRecipeRowWidget* row = CreateWidget<UCraftRecipeRowWidget>(GetOwningPlayer(), recipeRowClass);
		if (!row)
			continue;

		row->Setup(entry, this);

		if (UVerticalBoxSlot* boxSlot = Cast<UVerticalBoxSlot>(recipeList->AddChild(row)))
			boxSlot->SetPadding(recipeRowPadding);

		rows.Add(row);
	}

	if (emptyRecipeText)
		emptyRecipeText->SetVisibility(entries.IsEmpty() ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void UCraftWidget::RefreshSelection()
{
	if (!craftViewModel)
		return;

	const FCraftRecipeEntry* selected = craftViewModel->GetSelectedEntry();

	if (detailNameText)
		detailNameText->SetText(selected ? selected->displayName : FText::GetEmpty());

	if (detailResultText)
		detailResultText->SetText(selected ? selected->resultSummary : FText::GetEmpty());

	if (detailIngredientText)
		detailIngredientText->SetText(selected ? selected->ingredientSummary : FText::GetEmpty());

	for (UCraftRecipeRowWidget* row : rows)
	{
		if (row)
			row->SetSelected(row->GetRecipeId() == craftViewModel->GetSelectedRecipeId());
	}
}

void UCraftWidget::RefreshCount()
{
	if (!craftViewModel)
		return;

	const int32 maxCount = craftViewModel->GetMaxCount();

	if (countText)
		countText->SetText(craftViewModel->GetCountText());

	if (countSlider)
	{
		countSlider->SetMinValue(1.f);
		countSlider->SetMaxValue(static_cast<float>(maxCount));
		countSlider->SetValue(static_cast<float>(craftViewModel->GetCraftCount()));
		countSlider->SetIsEnabled(maxCount > 1);
	}

	if (craftButton)
		craftButton->SetIsEnabled(craftViewModel->CanCraft());

	if (blockReasonText)
		blockReasonText->SetText(craftViewModel->GetBlockReasonText());
}

void UCraftWidget::HandleCraftFieldChanged(uint8 field)
{
	switch (static_cast<ECraftField>(field))
	{
	case ECraftField::Recipes:
		RebuildList();
		break;

	case ECraftField::Selection:
		RefreshSelection();
		break;

	case ECraftField::Count:
		RefreshCount();
		break;

	default:
		break;
	}
}

UCraftingComponent* UCraftWidget::GetCrafting() const
{
	APawn* pawn = GetOwningPlayerPawn();
	return pawn ? pawn->FindComponentByClass<UCraftingComponent>() : nullptr;
}

void UCraftWidget::HandleCraftClicked()
{
	UCraftingComponent* crafting = GetCrafting();
	if (!crafting || !craftViewModel || craftViewModel->GetSelectedRecipeId().IsNone())
		return;

	if (crafting->Craft(craftViewModel->GetSelectedRecipeId(), craftViewModel->GetCraftCount()))
		OnCraftSucceededBP();

	craftViewModel->SetCraftCount(1);
	RefreshDisplay();
}

void UCraftWidget::HandleSliderChanged(float value)
{
	if (craftViewModel)
		craftViewModel->SetCraftCount(FMath::RoundToInt(value));
}

void UCraftWidget::HandleTabConsumable()
{
	SetCategory(ECraftCategory::ECC_Consumable);
}

void UCraftWidget::HandleTabEquipment()
{
	SetCategory(ECraftCategory::ECC_Equipment);
}

void UCraftWidget::HandleTabTool()
{
	SetCategory(ECraftCategory::ECC_Tool);
}

void UCraftWidget::HandleTabFacility()
{
	SetCategory(ECraftCategory::ECC_Facility);
}