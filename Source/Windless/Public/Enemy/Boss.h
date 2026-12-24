#pragma once

#include "CoreMinimal.h"
#include "Enemy/Enemy.h"
#include "Boss.generated.h"

class ABoss;
class UBossEncounterSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBossDeathSignature, ABoss*, deadBoss);

UCLASS()
class WINDLESS_API ABoss : public AEnemy
{
	GENERATED_BODY()

public:
	/* 전투 시스템(피격) */
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;


	/* 보스 전투 */
	void BeginEncounter(); // 보스 전투를 시작하는 함수
	void EndEncounter(); // 보스 전투를 종료하는 함수
	float GetBossHealthPercent() const; // 퍼센트 단위 보스 체력을 반환하는 함수


	/* 델리게이트 */
	UPROPERTY(BlueprintAssignable, Category = "Boss|Event")
	FOnBossDeathSignature onBossDeath; // 보스 사망 시 실행되는 델리게이트

protected:
	virtual void BeginPlay() override;
	virtual void ShowHealthBar() override;
	virtual void Die_Implementation() override;


	/* 보스 설정 */
	UPROPERTY(EditAnywhere, Category = "Boss")
	FText bossName; // 보스 이름


	/* 보스 전투 */
	UBossEncounterSubsystem* GetEncounters() const; // 보스 전투 서브시스템을 반환하는 함수


	/* 블루프린트용 함수 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Boss|Event")
	void OnBossDeathBP(); // 보스 사망 시 실행되는 블루프린트용 함수


public:
	/* 변수 Getter 함수 */
	FORCEINLINE FText GetBossName() const { return bossName; }
};