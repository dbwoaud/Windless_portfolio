#include "Mount/SnakeMount.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "NiagaraFunctionLibrary.h"

namespace
{
	bool TryPlayMountMontage(const USkeletalMeshComponent* mesh, UAnimMontage* montage, FOnMontageEnded onEnded)
	{
		UAnimInstance* animInstance = mesh ? mesh->GetAnimInstance() : nullptr;
		if (!animInstance || !montage || animInstance->Montage_Play(montage) <= 0.f)
			return false;

		animInstance->Montage_SetEndDelegate(onEnded, montage);
		return true;
	}
}

ASnakeMount::ASnakeMount()
{
	PrimaryActorTick.bCanEverTick = false;

	collisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	collisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetRootComponent(collisionBox);

	mountMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MountMesh"));
	mountMesh->SetupAttachment(collisionBox);
	mountMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ASnakeMount::Emerge()
{
	SpawnGroundBurst();
	if (!TryPlayMountMontage(mountMesh, emergeMontage, FOnMontageEnded::CreateUObject(this, &ASnakeMount::HandleEmergeEnded)))
		OnEmergeFinished.Broadcast();
}

void ASnakeMount::Submerge()
{
	if (!TryPlayMountMontage(mountMesh, submergeMontage, FOnMontageEnded::CreateUObject(this, &ASnakeMount::HandleSubmergeEnded)))
		OnSubmergeFinished.Broadcast();
}

void ASnakeMount::BeginPlay()
{
	Super::BeginPlay();
}

void ASnakeMount::HandleEmergeEnded(UAnimMontage* montage, bool bInterrupted)
{
	OnEmergeFinished.Broadcast();
}

void ASnakeMount::SpawnGroundBurst()
{
	if (groundBurstEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			groundBurstEffect,
			GetActorLocation(),
			GetActorRotation()
		);
	}
}

void ASnakeMount::HandleSubmergeEnded(UAnimMontage* montage, bool bInterrupted)
{
	OnSubmergeFinished.Broadcast();
}