#include "Level/SavePoint.h"
#include "Level/SavePointSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Components/BodyPartComponent.h"
#include "Components/InteractionSphereComponent.h"
#include "Components/MaintenanceComponent.h"
#include "Components/PlayerProgressionComponent.h"
#include "Components/PlayerSaveComponent.h"
#include "Interfaces/LightZoneInterface.h"
#include "Interfaces/WindlessPlayerInterface.h"
#include "GameFramework/Pawn.h"
#include "NavAreas/NavArea_Null.h"
#include "Windless/DebugMacro.h"
#include "Engine/World.h"
#include "Enemy/EnemyRespawnSubsystem.h" 

ASavePoint::ASavePoint()
{
	PrimaryActorTick.bCanEverTick = false;

	sceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = sceneRoot;

	savePointMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SavePointMesh"));
	savePointMesh->SetupAttachment(sceneRoot);
	savePointMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	interactionSphere = CreateDefaultSubobject<UInteractionSphereComponent>(TEXT("InteractionSphere"));
	interactionSphere->SetupAttachment(sceneRoot);

	respawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("RespawnPoint"));
	respawnPoint->SetupAttachment(sceneRoot);

	saveZoneSphere = CreateDefaultSubobject<USphereComponent>(TEXT("SaveZoneSphere"));
	saveZoneSphere->SetupAttachment(sceneRoot);
	saveZoneSphere->InitSphereRadius(saveZoneRadius);
	saveZoneSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	saveZoneSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	saveZoneSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	saveZoneSphere->SetCanEverAffectNavigation(true);
	saveZoneSphere->bDynamicObstacle = true;
	saveZoneSphere->SetAreaClassOverride(UNavArea_Null::StaticClass());
}

void ASavePoint::OnConstruction(const FTransform& transform)
{
	Super::OnConstruction(transform);
	if (saveZoneSphere)
		saveZoneSphere->SetSphereRadius(saveZoneRadius);
}

void ASavePoint::BeginPlay()
{
	Super::BeginPlay();

	if (saveZoneSphere)
	{
		saveZoneSphere->SetSphereRadius(saveZoneRadius);
		saveZoneSphere->OnComponentBeginOverlap.AddDynamic(this, &ASavePoint::OnSaveZoneBeginOverlap);
		saveZoneSphere->OnComponentEndOverlap.AddDynamic(this, &ASavePoint::OnSaveZoneEndOverlap);
	}

#if !UE_BUILD_SHIPPING
	if (savePointId.IsNone())
		UE_LOG(LogWindless, Error, TEXT("[세이브] savePointId 미지정: %s (디테일 패널에서 지정 필요)"), *GetName());
#endif

	if (USavePointSubsystem* savePoints = GetSavePointSubsystem())
		savePoints->RegisterSavePoint(this);
	RefreshActivationState();

	if (saveZoneSphere)
	{
		TArray<AActor*> overlappingActors;
		saveZoneSphere->GetOverlappingActors(overlappingActors, APawn::StaticClass());
		for (AActor* actor : overlappingActors)
			HandlePlayerEnter(actor);
	}
}

void ASavePoint::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(overlappingPlayer))
		HandlePlayerExit(overlappingPlayer);
	overlappingPlayer = nullptr;

	if (USavePointSubsystem* savePoints = GetSavePointSubsystem())
		savePoints->UnregisterSavePoint(this);

	Super::EndPlay(EndPlayReason);
}

void ASavePoint::Interact_Implementation(AActor* interactor)
{
	USavePointSubsystem* savePoints = GetSavePointSubsystem();
	if (!interactor || !interactor->Implements<UWindlessPlayerInterface>() || !savePoints || savePointId.IsNone())
		return;

	if (savePoints->ActivateSavePoint(this))
	{
		RefreshActivationState();
		OnActivatedBP();
	}

	savePoints->TouchActivationOrder(savePointId);
	ApplyRestEffects(interactor);
	OnRestedBP();

	if (UMaintenanceComponent* maintenance = interactor->FindComponentByClass<UMaintenanceComponent>())
		maintenance->EnterMaintenance(this);
}

FText ASavePoint::GetInteractionText_Implementation()
{
	return IsActivated() ? interactionText : activateText;
}

bool ASavePoint::CanInteract_Implementation(AActor* interactor)
{
	return !savePointId.IsNone();
}

FVector ASavePoint::GetRespawnLocation() const
{
	return respawnPoint ? respawnPoint->GetComponentLocation() : GetActorLocation();
}

FRotator ASavePoint::GetRespawnRotation() const
{
	return respawnPoint ? respawnPoint->GetComponentRotation() : GetActorRotation();
}

bool ASavePoint::IsActivated() const
{
	const USavePointSubsystem* savePoints = GetSavePointSubsystem();
	return savePoints && savePoints->IsActivated(savePointId);
}

void ASavePoint::RefreshActivationState()
{
	const bool bActivated = IsActivated();
	if (bActivationStateInitialized && bActivated == bCachedActivated)
		return;

	bActivationStateInitialized = true;
	bCachedActivated = bActivated;

	if (IsValid(overlappingPlayer))
		SetBodyPartRegen(overlappingPlayer, bActivated);

	OnActivationStateChangedBP(bActivated);
}

bool ASavePoint::IsLocationInSafeZone(const FVector& location) const
{
	if (!saveZoneSphere)
		return false;

	const float radius = saveZoneSphere->GetScaledSphereRadius();
	return FVector::DistSquared(location, saveZoneSphere->GetComponentLocation()) <= FMath::Square(radius);
}

void ASavePoint::OnSaveZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	HandlePlayerEnter(OtherActor);
}

void ASavePoint::OnSaveZoneEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	HandlePlayerExit(OtherActor);
}

void ASavePoint::HandlePlayerEnter(AActor* player)
{
	ILightZoneInterface* lightZone = Cast<ILightZoneInterface>(player);
	if (!lightZone || overlappingPlayer == player)
		return;

	overlappingPlayer = player;
	lightZone->EnterLightZone();
	SetBodyPartRegen(player, IsActivated());
}

void ASavePoint::HandlePlayerExit(AActor* player)
{
	ILightZoneInterface* lightZone = Cast<ILightZoneInterface>(player);
	if (!lightZone || overlappingPlayer != player)
		return;

	overlappingPlayer = nullptr;
	lightZone->ExitLightZone();
	SetBodyPartRegen(player, false);
}

void ASavePoint::SetBodyPartRegen(AActor* player, bool bActive) const
{
	if (!player)
		return;

	if (UBodyPartComponent* bodyParts = player->FindComponentByClass<UBodyPartComponent>())
		bodyParts->SetSaveZoneActive(bActive);
}

void ASavePoint::ApplyRestEffects(AActor* player)
{
	if (UPlayerProgressionComponent* progression = player->FindComponentByClass<UPlayerProgressionComponent>())
		progression->RestAtSavePoint();

	UWorld* world = GetWorld();
	if (UEnemyRespawnSubsystem* respawn = world ? world->GetSubsystem<UEnemyRespawnSubsystem>() : nullptr)
		respawn->RespawnAll();

	if (UPlayerSaveComponent* saveComponent = player->FindComponentByClass<UPlayerSaveComponent>())
		saveComponent->RequestSave(savePointId, GetRespawnLocation(), GetRespawnRotation());
}

USavePointSubsystem* ASavePoint::GetSavePointSubsystem() const
{
	UWorld* world = GetWorld();
	return world ? world->GetSubsystem<USavePointSubsystem>() : nullptr;
}