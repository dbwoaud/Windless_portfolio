#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Characters/StrongStagger.h"
#include "PlayerStaggerComponent.generated.h"

class ABaseCharacter;

DECLARE_DELEGATE(FOnPlayerStrongStaggerEnded);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WINDLESS_API UPlayerStaggerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerStaggerComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	/* 강한 경직 */
	void BeginStrongStagger(const FVector& fromLocation); // 강한 경직을 시작하는 함수
	bool TryRollGetUp(); // 다운 중 구르기 입력 시 실행되는 함수
	void CancelStagger(); // 강한 경직을 취소하는 함수


	/* 델리게이트 */
	FOnPlayerStrongStaggerEnded onStrongStaggerEnded; // 강한 경직이 끝났을 때 실행되는 델리게이트

private:
	/* 캐시 변수 */
	ABaseCharacter* GetOwnerCharacter() const; // 소유 캐릭터를 반환하는 함수

	FStrongStaggerMotion motion; // 강한 경직 동작
	float elapsed = 0.f; // 현재 시간


	/* 강한 경직 */
	void FinishStagger(const TCHAR* reason, float blendOut); // 강한 경직을 종료하는 함수
	void ResetStagger(); // 경직 상태를 초기화하는 함수


	/* 디버그용 */
	void DrawStaggerDebug() const; // 화면에 남은 시간을 표시하는 함수

	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bLogStagger = false; // 로그 출력 여부

	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bDrawStagger = false; // 남은 시간 표시 여부

public:
	/* 변수 Getter 함수 */
	FORCEINLINE bool IsStrongStaggered() const { return motion.IsActive(); }
	FORCEINLINE EStrongStaggerPhase GetPhase() const { return motion.GetPhase(); }
	FORCEINLINE float GetRemaining() const { return IsStrongStaggered() ? FMath::Max(0.f, motion.GetTimes().GetTotal() - elapsed) : 0.f; }
};