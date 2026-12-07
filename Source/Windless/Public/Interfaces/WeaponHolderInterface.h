#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Characters/CharacterTypes.h"
#include "Items/ItemTypes.h"
#include "WeaponHolderInterface.generated.h"

class AWeapon;

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UWeaponHolderInterface : public UInterface
{
	GENERATED_BODY()
};

class WINDLESS_API IWeaponHolderInterface
{
	GENERATED_BODY()

public:
	/* 무기 */
	virtual AWeapon* GetLeftHandWeapon() const = 0; // 왼손 무기를 반환하는 함수
	virtual AWeapon* GetRightHandWeapon() const = 0; // 오른손 무기를 반환하는 함수
	virtual void SetHandWeapon(EEquipSlot slot, AWeapon* weapon) = 0; // 손 무기를 교체하는 함수
	virtual ECharacterState GetCharacterState() const = 0; // 무기 장착 상태를 반환하는 함수
};