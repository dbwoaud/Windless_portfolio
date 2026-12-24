#include "HUD/WindlessHUD.h"
#include "HUD/WindlessOverlay.h"
#include "Enemy/Boss.h"
#include "Enemy/BossEncounterSubsystem.h"
#include "UI/ViewModel/BossStatusViewModel.h"

void AWindlessHUD::BeginPlay()
{
	Super::BeginPlay();
	UWorld* world = GetWorld();
	if (world)
	{
		APlayerController* controller = world->GetFirstPlayerController();
		if (controller && windlessOverlayClass)
		{
			windlessOverlay = CreateWidget<UWindlessOverlay>(controller, windlessOverlayClass);
			windlessOverlay->AddToViewport();
		}
	}

	BindBossEncounter();
}

void AWindlessHUD::BindBossEncounter()
{
	const UWorld* world = GetWorld();
	UBossEncounterSubsystem* encounters = world ? world->GetSubsystem<UBossEncounterSubsystem>() : nullptr;
	if (!encounters || !windlessOverlay)
		return;

	bossStatusViewModel = NewObject<UBossStatusViewModel>(this);
	encounters->onEncounterUpdated.AddUObject(this, &AWindlessHUD::RefreshBossStatus);

	RefreshBossStatus();
	windlessOverlay->BindBossStatusViewModel(bossStatusViewModel);
}

void AWindlessHUD::RefreshBossStatus()
{
	const UWorld* world = GetWorld();
	const UBossEncounterSubsystem* encounters = world ? world->GetSubsystem<UBossEncounterSubsystem>() : nullptr;
	if (!encounters || !bossStatusViewModel)
		return;

	const ABoss* boss = encounters->GetActiveBoss();
	if (boss)
	{
		bossStatusViewModel->SetBossName(boss->GetBossName());
		bossStatusViewModel->SetHealthPercent(boss->GetBossHealthPercent());
	}

	bossStatusViewModel->SetVisible(boss != nullptr);
}
