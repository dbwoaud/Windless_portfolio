#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "UI/ViewModel/InventoryViewModel.h"
#include "Components/InventoryComponent.h"
#include "Algo/Count.h"

namespace
{
	struct FInventoryFieldRecorder
	{
		TArray<uint8> fields;

		void Watch(UWindlessViewModel* viewModel)
		{
			viewModel->onFieldChanged.AddLambda([this](uint8 field) { fields.Add(field); });
		}

		int32 CountOf(EInventoryField field) const
		{
			return Algo::Count(fields, static_cast<uint8>(field));
		}
	};
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryViewCoalesceTest, "Windless.UI.Inventory.Coalesce",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FInventoryViewCoalesceTest::RunTest(const FString& Parameters)
{
	UInventoryViewModel* viewModel = NewObject<UInventoryViewModel>();
	UInventoryComponent* player = NewObject<UInventoryComponent>();
	FInventoryFieldRecorder recorder;
	recorder.Watch(viewModel);

	int32 scheduleCount = 0;
	viewModel->onPendingAdded.BindLambda([&scheduleCount]() { ++scheduleCount; });
	viewModel->SetPlayerInventory(player);

	/* 장착 한 번  */
	player->OnEquipmentChanged.Broadcast();
	player->OnInventoryChanged.Broadcast();
	TestEqual(TEXT("바로 알리지 않음"), recorder.fields.Num(), 0);
	TestEqual(TEXT("갱신 예약은 1회"), scheduleCount, 1);

	viewModel->FlushPendingFields();
	TestEqual(TEXT("가방 그리드 1회"), recorder.CountOf(EInventoryField::PlayerItems), 1);
	TestEqual(TEXT("장비 칸 1회"), recorder.CountOf(EInventoryField::Equipment), 1);
	TestEqual(TEXT("소모품 칸 1회"), recorder.CountOf(EInventoryField::QuickSlots), 1);
	TestEqual(TEXT("창고는 갱신하지 않음"), recorder.CountOf(EInventoryField::StorageItems), 0);
	TestFalse(TEXT("모두 비움"), viewModel->HasPendingFields());

	/* 다음 변경은 다시 예약 */
	recorder.fields.Reset();
	player->OnQuickSlotChanged.Broadcast(EQuickSlot::EQS_Consume1);
	TestEqual(TEXT("다시 예약"), scheduleCount, 2);
	viewModel->FlushPendingFields();
	TestEqual(TEXT("퀵슬롯만 바뀌면 장비 칸은 제외"), recorder.CountOf(EInventoryField::Equipment), 0);
	TestEqual(TEXT("소모품 칸 갱신"), recorder.CountOf(EInventoryField::QuickSlots), 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryViewStorageTest, "Windless.UI.Inventory.Storage",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FInventoryViewStorageTest::RunTest(const FString& Parameters)
{
	UInventoryViewModel* viewModel = NewObject<UInventoryViewModel>();
	UInventoryComponent* player = NewObject<UInventoryComponent>();
	UInventoryComponent* firstStorage = NewObject<UInventoryComponent>();
	UInventoryComponent* secondStorage = NewObject<UInventoryComponent>();
	FInventoryFieldRecorder recorder;
	recorder.Watch(viewModel);
	viewModel->SetPlayerInventory(player);

	/* 연결은 바로 알리고, 같은 창고는 무시 */
	viewModel->SetStorageInventory(firstStorage);
	viewModel->SetStorageInventory(firstStorage);
	TestEqual(TEXT("창고 연결 1회"), recorder.CountOf(EInventoryField::Storage), 1);

	/* 창고 변경은 창고 그리드만 */
	recorder.fields.Reset();
	firstStorage->OnInventoryChanged.Broadcast();
	viewModel->FlushPendingFields();
	TestEqual(TEXT("창고 그리드 갱신"), recorder.CountOf(EInventoryField::StorageItems), 1);
	TestEqual(TEXT("다른 영역은 제외"), recorder.fields.Num(), 1);

	/* 창고를 바꾸면 이전 창고는 듣지 않음 */
	viewModel->SetStorageInventory(secondStorage);
	firstStorage->OnInventoryChanged.Broadcast();
	TestFalse(TEXT("이전 창고 구독 해제"), viewModel->HasPendingFields());

	/* 연결 해제 */
	secondStorage->OnInventoryChanged.Broadcast();
	viewModel->Disconnect();
	TestFalse(TEXT("쌓인 변경도 비움"), viewModel->HasPendingFields());
	player->OnInventoryChanged.Broadcast();
	secondStorage->OnInventoryChanged.Broadcast();
	TestFalse(TEXT("해제 후에는 듣지 않음"), viewModel->HasPendingFields());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryViewTransferTest, "Windless.UI.Inventory.TransferTarget",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
	bool FInventoryViewTransferTest::RunTest(const FString& Parameters)
{
	UInventoryViewModel* viewModel = NewObject<UInventoryViewModel>();
	UInventoryComponent* player = NewObject<UInventoryComponent>();
	UInventoryComponent* storage = NewObject<UInventoryComponent>();
	viewModel->SetPlayerInventory(player);

	TestTrue(TEXT("창고가 없으면 대상 없음"), viewModel->GetTransferTarget(player) == nullptr);

	viewModel->SetStorageInventory(storage);
	TestTrue(TEXT("가방 -> 창고"), viewModel->GetTransferTarget(player) == storage);
	TestTrue(TEXT("창고 -> 가방"), viewModel->GetTransferTarget(storage) == player);
	TestTrue(TEXT("관계없는 인벤토리"), viewModel->GetTransferTarget(NewObject<UInventoryComponent>()) == nullptr);
	TestTrue(TEXT("원본 없음"), viewModel->GetTransferTarget(nullptr) == nullptr);
	return true;
}

#endif