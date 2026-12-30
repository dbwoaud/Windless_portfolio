#include "Components/MountComponent.h"
#include "Mount/SnakeMount.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/BoxComponent.h"

UMountComponent::UMountComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UMountComponent::Mount()
{
	if (!CanMount())
		return;

	SetPhase(EMountPhase::EMP_Mounting);

	if (!TrySpawnMount())
	{
		SetPhase(EMountPhase::EMP_Grounded);
		return;
	}

	SetMountCollision();
	currentMount->OnEmergeFinished.AddUObject(this, &UMountComponent::OnMountEmerged);
	currentMount->Emerge();
}

void UMountComponent::Dismount()
{
	if (!ownerCharacter || currentMount == nullptr)
		return;

	SetPhase(EMountPhase::EMP_Dismounting);

	ResetMountCollision();
	MoveToGround();
	DisapplyMountEffect();

	FDetachmentTransformRules rules(EDetachmentRule::KeepWorld, true);
	currentMount->DetachFromActor(rules);
	currentMount->OnSubmergeFinished.AddUObject(this, &UMountComponent::OnMountSubmerged);
	currentMount->Submerge();
}

void UMountComponent::ForceDismount()
{
	if (!ownerCharacter || currentMount == nullptr)
		return;

	if (phase == EMountPhase::EMP_Mounted)
	{
		MoveToGround();
		DisapplyMountEffect();
	}

	ResetMountCollision();
	currentMount->OnEmergeFinished.RemoveAll(this);
	currentMount->OnSubmergeFinished.RemoveAll(this);
	currentMount->Destroy();
	currentMount = nullptr;

	SetPhase(EMountPhase::EMP_Grounded);
}

void UMountComponent::BeginPlay()
{
	Super::BeginPlay();
	ownerCharacter = Cast<ACharacter>(GetOwner());
}

void UMountComponent::OnMountEmerged()
{
	if (!ownerCharacter || currentMount == nullptr)
	{
		SetPhase(EMountPhase::EMP_Grounded);
		return;
	}

	MoveToMountSocket();
	currentMount->AttachToComponent(ownerCharacter->GetRootComponent(), FAttachmentTransformRules::KeepWorldTransform);
	currentMount->SetActorRelativeRotation(mountMeshRotationOffset);
	ApplyMountEffect();
	SetPhase(EMountPhase::EMP_Mounted);
}

bool UMountComponent::CanMount() const
{
	if (!ownerCharacter || snakeMountClass == nullptr)
		return false;

	if (phase != EMountPhase::EMP_Grounded)
		return false;

	if (const UCharacterMovementComponent* movement = ownerCharacter->GetCharacterMovement())
		return movement->IsMovingOnGround();

	return true;
}

bool UMountComponent::TrySpawnMount()
{
	const FVector spawnLocation = ownerCharacter->GetActorLocation() - FVector(0.f, 0.f, GetCapsuleHalfHeight());
	FActorSpawnParameters params;
	params.Owner = ownerCharacter;
	params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	currentMount = GetWorld()->SpawnActor<ASnakeMount>(snakeMountClass, spawnLocation, ownerCharacter->GetActorRotation(), params);
	if (currentMount == nullptr)
		return false;

	currentMount->SetOwner(ownerCharacter);
	return true;
}

void UMountComponent::SetMountCollision()
{
	if (ownerCharacter->GetCapsuleComponent())
		ownerCharacter->GetCapsuleComponent()->IgnoreActorWhenMoving(currentMount, true);
}

void UMountComponent::MoveToMountSocket()
{
	USkeletalMeshComponent* snakeMesh = currentMount->GetMountMesh();
	if (!snakeMesh)
		return;

	snakeMesh->RefreshBoneTransforms();
	snakeMesh->UpdateComponentToWorld();

	const FVector socketLocation = snakeMesh->GetSocketLocation(FName("RiderSocket"));
	const FVector playerLocation = ownerCharacter->GetActorLocation() - FVector(0.f, 0.f, GetCapsuleHalfHeight());
	const FVector offset = socketLocation - playerLocation;
	ownerCharacter->AddActorWorldOffset(offset, false, nullptr, ETeleportType::TeleportPhysics);
}

void UMountComponent::ApplyMountEffect()
{
	if (UCharacterMovementComponent* move = ownerCharacter->GetCharacterMovement())
		move->MaxStepHeight += mountStepHeightBoost;
}

void UMountComponent::OnMountSubmerged()
{
	if (currentMount)
	{
		currentMount->Destroy();
		currentMount = nullptr;
	}
	SetPhase(EMountPhase::EMP_Grounded);
}

void UMountComponent::ResetMountCollision()
{
	if (ownerCharacter->GetCapsuleComponent())
		ownerCharacter->GetCapsuleComponent()->IgnoreActorWhenMoving(currentMount, false);
	if (UBoxComponent* mountBox = currentMount->GetCollisionBox())
		mountBox->IgnoreActorWhenMoving(ownerCharacter, false);
}

void UMountComponent::MoveToGround()
{
	USkeletalMeshComponent* snakeMesh = currentMount->GetMountMesh();
	if (!snakeMesh)
		return;

	const float socketLocationZ = snakeMesh->GetSocketLocation(FName("RiderSocket")).Z;
	const float playerLocationZ = ownerCharacter->GetActorLocation().Z - GetCapsuleHalfHeight();
	const float height = socketLocationZ - playerLocationZ; 
	ownerCharacter->AddActorWorldOffset(FVector(0.f, 0.f, -height), false, nullptr, ETeleportType::TeleportPhysics);
}

void UMountComponent::DisapplyMountEffect()
{
	if (UCharacterMovementComponent* move = ownerCharacter->GetCharacterMovement())
		move->MaxStepHeight -= mountStepHeightBoost;
}

void UMountComponent::SetPhase(EMountPhase newPhase)
{
	phase = newPhase;
	OnMountPhaseChanged.Broadcast(newPhase);
}

float UMountComponent::GetCapsuleHalfHeight() const
{
	if (ownerCharacter && ownerCharacter->GetCapsuleComponent())
		return ownerCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	return 90.f;
}