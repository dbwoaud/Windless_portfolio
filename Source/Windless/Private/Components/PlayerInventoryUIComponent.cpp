#include "Components/PlayerInventoryUIComponent.h"
#include "Components/InventoryComponent.h"
#include "EnhancedInputComponent.h"
#include "Input/WindlessInputConfig.h"
#include "UI/InventoryWidget.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

UPlayerInventoryUIComponent::UPlayerInventoryUIComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UPlayerInventoryUIComponent::BindInventoryUIInputs(UEnhancedInputComponent* enhancedInput, const UWindlessInputConfig& input)
{
	if (!enhancedInput)
		return;

	enhancedInput->BindAction(input.inventoryToggleAction, ETriggerEvent::Started, this, &UPlayerInventoryUIComponent::Toggle);
}

bool UPlayerInventoryUIComponent::IsOpen() const
{
	return inventoryWidget && inventoryWidget->IsInViewport();
}

void UPlayerInventoryUIComponent::Toggle()
{
	if (canToggleQuery.IsBound() && !canToggleQuery.Execute())
		return;

	if (IsOpen())
		Close();
	else
		Open();
}

void UPlayerInventoryUIComponent::Open(UInventoryComponent* storageInventory)
{
	APlayerController* controller = GetOwnerController();
	if (!controller || !inventoryWidgetClass || IsOpen())
		return;

	inventoryWidget = CreateWidget<UInventoryWidget>(controller, inventoryWidgetClass);
	if (!inventoryWidget)
		return;

	inventoryWidget->AddToViewport();
	onToggled.Broadcast(true);

	FInputModeGameAndUI uiMode;
	uiMode.SetWidgetToFocus(inventoryWidget->TakeWidget());
	controller->SetInputMode(uiMode);
	controller->bShowMouseCursor = true;

	if (storageInventory)
		inventoryWidget->SetStorageInventory(storageInventory);
}

void UPlayerInventoryUIComponent::Close()
{
	if (!IsOpen())
		return;

	inventoryWidget->SetStorageInventory(nullptr);
	inventoryWidget->RemoveFromParent();
	inventoryWidget = nullptr;
	onToggled.Broadcast(false);

	if (APlayerController* controller = GetOwnerController())
	{
		controller->SetInputMode(FInputModeGameOnly());
		controller->bShowMouseCursor = false;
	}
}

void UPlayerInventoryUIComponent::ToggleStorage(UInventoryComponent* storageInventory)
{
	if (!storageInventory)
		return;

	if (IsOpen())
	{
		Close();
		return;
	}

	Open(storageInventory);
}

APlayerController* UPlayerInventoryUIComponent::GetOwnerController() const
{
	const APawn* pawn = Cast<APawn>(GetOwner());
	return pawn ? Cast<APlayerController>(pawn->GetController()) : nullptr;
}