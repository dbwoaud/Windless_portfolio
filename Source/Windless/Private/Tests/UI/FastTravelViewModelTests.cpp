#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/ViewModel/FastTravelViewModel.h"

namespace
{
	FMapMarkerView MakeMapMarker(FName markerId, const TCHAR* label, EMapMarkerType type)
	{
		FMapMarkerView marker;
		marker.markerId = markerId;
		marker.label = FText::FromString(label);
		marker.type = type;
		return marker;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFastTravelViewSelectionTest, "Windless.UI.FastTravel.Selection",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FFastTravelViewSelectionTest::RunTest(const FString& Parameters)
{
	const FMapMarkerView gate = MakeMapMarker(TEXT("Gate"), TEXT("성문"), EMapMarkerType::EMMT_SavePoint);
	const FMapMarkerView tower = MakeMapMarker(TEXT("Tower"), TEXT("탑"), EMapMarkerType::EMMT_Landmark);
	UFastTravelViewModel* viewModel = NewObject<UFastTravelViewModel>();

	/* 빠른 이동 목적지 선택 */
	viewModel->SetMarkers({ gate, tower });
	TestTrue(TEXT("처음에는 선택 없음"), viewModel->GetSelectedId().IsNone());
	viewModel->SelectDestination(TEXT("Gate"));
	TestEqual(TEXT("목적지 이름"), viewModel->GetDestinationName().ToString(), FString(TEXT("성문")));

	/* 지도를 다시 열면 선택 유지 및 재알림 */
	TArray<uint8> fields;
	viewModel->onFieldChanged.AddLambda([&fields](uint8 field) { fields.Add(field); });
	viewModel->SetMarkers({ gate, tower });
	TestTrue(TEXT("선택 유지"), viewModel->GetSelectedId() == FName(TEXT("Gate")));
	TestTrue(TEXT("마커 다음에 선택을 알림"), fields == TArray<uint8>({
		static_cast<uint8>(EFastTravelField::Markers), static_cast<uint8>(EFastTravelField::Selection) }));

	/* 세이브포인트가 사라지면 선택 해제 */
	viewModel->SetMarkers({ tower });
	TestTrue(TEXT("선택 해제"), viewModel->GetSelectedId().IsNone());
	TestTrue(TEXT("이름 비움"), viewModel->GetDestinationName().IsEmpty());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFastTravelViewBlockReasonTest, "Windless.UI.FastTravel.BlockReason",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FFastTravelViewBlockReasonTest::RunTest(const FString& Parameters)
{
	UFastTravelViewModel* viewModel = NewObject<UFastTravelViewModel>();
	int32 notifyCount = 0;
	viewModel->onFieldChanged.AddLambda([&notifyCount](uint8) { ++notifyCount; });

	/* 처음 값과 같아도 알림 */
	viewModel->SetBlockReason(EFastTravelBlockReason::EFTB_NotActive);
	TestEqual(TEXT("화면 초기화를 위해 알림"), notifyCount, 1);
	TestFalse(TEXT("목적지가 없으면 이동 불가"), viewModel->CanTravel());
	TestEqual(TEXT("선택 안내"), viewModel->GetBlockReasonText().ToString(), FString(TEXT("목적지를 선택하세요")));

	viewModel->SetBlockReason(EFastTravelBlockReason::EFTB_SamePoint);
	TestEqual(TEXT("현재 위치 안내"), viewModel->GetBlockReasonText().ToString(), FString(TEXT("이미 이 세이브포인트에 있습니다")));

	viewModel->SetBlockReason(EFastTravelBlockReason::EFTB_None);
	TestTrue(TEXT("이동 가능"), viewModel->CanTravel());
	TestTrue(TEXT("안내 없음"), viewModel->GetBlockReasonText().IsEmpty());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFastTravelProjectionTest, "Windless.UI.FastTravel.Projection",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FFastTravelProjectionTest::RunTest(const FString& Parameters)
{
	const FMapProjection projection{ FVector2D(-100.0, -100.0), FVector2D(200.0, 200.0), FVector2D(900.0, 620.0) };

	TestTrue(TEXT("월드 중심은 지도 중심"), projection.ToMap(FVector::ZeroVector).Equals(FVector2D(450.0, 310.0)));
	TestTrue(TEXT("시작점은 좌상단"), projection.ToMap(FVector(-100.0, -100.0, 50.0)).Equals(FVector2D::ZeroVector));
	TestTrue(TEXT("범위 밖은 가장자리로 제한"), projection.ToMap(FVector(500.0, -500.0, 0.0)).Equals(FVector2D(900.0, 0.0)));
	TestTrue(TEXT("월드 범위 0이면 원점"), FMapProjection().ToMap(FVector(10.0, 10.0, 0.0)).Equals(FVector2D::ZeroVector));
	return true;
}

#endif