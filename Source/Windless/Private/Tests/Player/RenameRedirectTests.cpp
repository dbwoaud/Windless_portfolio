#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Characters/WindlessAnimInstance.h"
#include "Characters/WindlessCharacter.h"
#include "UObject/CoreRedirects.h"
#include "UObject/UnrealType.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRenameRedirectTest, "Windless.Player.RenameRedirect",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FRenameRedirectTest::RunTest(const FString& Parameters)
{
	auto FindNewName = [](ECoreRedirectFlags type, const FString& oldPath)
		{
			return FCoreRedirects::GetRedirectedName(type, FCoreRedirectObjectName(oldPath)).ObjectName;
		};

	/* 애님 인스턴스 변수 */
	const TCHAR* propertyNames[] = { TEXT("Falling"), TEXT("Crouched"), TEXT("Mounted") };
	for (const TCHAR* propertyName : propertyNames)
	{
		const FString oldPath = FString::Printf(TEXT("/Script/Windless.WindlessAnimInstance.is%s"), propertyName);
		const FName newName(*FString::Printf(TEXT("bIs%s"), propertyName));

		TestEqual(*oldPath, FindNewName(ECoreRedirectFlags::Type_Property, oldPath), newName);
		TestNotNull(*newName.ToString(), FindFProperty<FProperty>(UWindlessAnimInstance::StaticClass(), newName));
	}

	/* 캐릭터 함수 */
	const FString oldFunction = TEXT("/Script/Windless.WindlessCharacter.GetTimeSinceLastDamage");
	const FName newFunction = TEXT("GetCombatTimeRemaining");

	TestEqual(*oldFunction, FindNewName(ECoreRedirectFlags::Type_Function, oldFunction), newFunction);
	TestNotNull(*newFunction.ToString(), AWindlessCharacter::StaticClass()->FindFunctionByName(newFunction));
	return true;
}

#endif