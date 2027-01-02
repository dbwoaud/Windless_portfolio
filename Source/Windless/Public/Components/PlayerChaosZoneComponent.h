#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerChaosZoneComponent.generated.h"

class AChaosZoneVolume;
class UAttributeComponent;
enum class EChaosZone : uint8;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WINDLESS_API UPlayerChaosZoneComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerChaosZoneComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	/* 구역 출입 */
	void EnterLightZone(); // 세이브포인트 빛에 들어왔을 때 실행되는 함수
	void ExitLightZone(); // 세이브포인트 빛에서 나갔을 때 실행되는 함수
	void AddZone(const AChaosZoneVolume* zone); // 빛/어둠 볼륨에 들어왔을 때 실행되는 함수
	void RemoveZone(const AChaosZoneVolume* zone); // 빛/어둠 볼륨에서 나갔을 때 실행되는 함수


	/* 구역 확인 */
	EChaosZone GetZone(float& outLimit) const; // 현재 구역과 한계값을 반환하는 함수
	bool IsInLightZone() const; // 빛 구역 안인지 확인하는 함수

protected:
	virtual void BeginPlay() override;

private:
	/* 캐시 변수 */
	UPROPERTY()
	TObjectPtr<UAttributeComponent> attributes = nullptr; // 소유자의 속성 컴포넌트

	TArray<TWeakObjectPtr<const AChaosZoneVolume>> zones; // 현재 겹친 빛/어둠 볼륨
	int32 lightZoneCount = 0; // 현재 겹친 세이브포인트 빛 수
};