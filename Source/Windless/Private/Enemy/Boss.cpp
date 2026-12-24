#include "Enemy/Boss.h"
#include "Components/AttributeComponent.h"
#include "Enemy/BossEncounterSubsystem.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Windless/DebugMacro.h"

float ABoss::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (UBossEncounterSubsystem* encounters = GetEncounters())
		encounters->NotifyHealthChanged(this);

	return applied;
}

void ABoss::BeginEncounter()
{
	UBossEncounterSubsystem* encounters = GetEncounters();
	if (encounters && encounters->BeginEncounter(this))
		UE_LOG(LogWindless, Log, TEXT("[보스] 조우: %s"), *bossName.ToString());
}

void ABoss::EndEncounter()
{
	if (UBossEncounterSubsystem* encounters = GetEncounters())
		encounters->EndEncounter(this);
}

float ABoss::GetBossHealthPercent() const
{
	return attributes ? attributes->GetHealthPercent() : 0.f;
}

void ABoss::BeginPlay()
{
	Super::BeginPlay();
	HideHealthBar();
}

void ABoss::ShowHealthBar()
{
}

void ABoss::Die_Implementation()
{
	const bool bAlreadyDead = (enemyState == EEnemyState::EES_Dead);

	Super::Die_Implementation();
	if (bAlreadyDead)
		return;

	EndEncounter();
	UE_LOG(LogWindless, Warning, TEXT("%s 보스 사망"), *GetName());

	OnBossDeathBP();
	onBossDeath.Broadcast(this);
}

UBossEncounterSubsystem* ABoss::GetEncounters() const
{
	const UWorld* world = GetWorld();
	return world ? world->GetSubsystem<UBossEncounterSubsystem>() : nullptr;
}