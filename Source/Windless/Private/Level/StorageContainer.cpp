#include "Level/StorageContainer.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InteractionSphereComponent.h"
#include "Components/InventoryComponent.h"
#include "Components/PlayerInventoryUIComponent.h"
#include "Windless/DebugMacro.h"
#include "Items/Storage/SharedStorageSubsystem.h"

AStorageContainer::AStorageContainer()
{
	PrimaryActorTick.bCanEverTick = false;

	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(mesh);

	interactionSphere = CreateDefaultSubobject<UInteractionSphereComponent>(TEXT("InteractionSphere"));
	interactionSphere->SetupAttachment(GetRootComponent());
	interactionSphere->InitSphereRadius(200.f);

	storageInventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("StorageInventory"));
}

void AStorageContainer::Interact_Implementation(AActor* interactor)
{
	UPlayerInventoryUIComponent* inventoryUI = interactor ? interactor->FindComponentByClass<UPlayerInventoryUIComponent>() : nullptr;
	if (!inventoryUI || !storageInventory)
		return;

	inventoryUI->ToggleStorage(storageInventory);
}

FText AStorageContainer::GetInteractionText_Implementation()
{
	return FText::FromString(FString::Printf(TEXT("%s  %s"), *interactionText.ToString(), *containerName.ToString()));
}

bool AStorageContainer::CanInteract_Implementation(AActor* interactor)
{
	return true;
}

void AStorageContainer::BeginPlay()
{
	Super::BeginPlay();	
}