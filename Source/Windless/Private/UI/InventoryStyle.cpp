#include "UI/InventoryStyle.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "UI/ItemGridWidget.h"
#include "UI/WindlessUIStyle.h"

#define LOCTEXT_NAMESPACE "InventoryStyle"

namespace BagLayout
{
	const float Side = 64.f;
	const float Top = 122.f;
	const float Bottom = 72.f;
	const float Gap = 8.f;
	const float EquipEnd = 0.30f;
	const float BagEnd = 0.66f;
	const float CellSize = 92.f;
	const float GridTop = Top + 46.f;
	const float DetailTop = GridTop + CellSize * 6.f + 34.f;
	const float DollScale = 1.12f;
}

namespace
{
	/* 가방 화면 스타일 */
	struct FInventoryStyler
	{
		UUserWidget* widget = nullptr; // 꾸밀 가방 위젯
		UWidgetTree* tree = nullptr;   // 위젯 트리
		UCanvasPanel* root = nullptr;  // 최상위 캔버스

		/* 영역 */
		void StyleCommonWidgets() const; // 기존 패널과 글자에 공용 스타일을 입히는 함수
		void AddPageFrame() const; // 배경, 머리말, 키 안내를 추가하는 함수
		void AddSectionFrames() const; // 장비, 가방, 상자 영역의 틀을 추가하는 함수
		void PlaceDoll() const; // 장비 인형을 배치하는 함수
		void AddStatusRow() const; // 플레이어 상태 줄을 추가하는 함수
		void PlaceGrid() const; // 가방 격자를 배치하는 함수
		void AddDetailArea() const; // 아이템 설명 영역을 추가하는 함수
		void PlaceStorageArea() const; // 상자 영역을 배치하는 함수

		/* 헬퍼 함수 */
		template <typename T>
		T* Find(const TCHAR* name) const { return Cast<T>(tree->FindWidget(name)); } // 이름으로 위젯을 찾는 함수

		void Place(UWidget* child, const FAnchors& anchors, const FMargin& offsets, const FVector2D& alignment, bool bAutoSize, int32 zOrder = 0) const; // 위젯을 캔버스에 배치하는 함수
		void AddFrame(float from, float to, float left, float right, const FText& title) const; // 제목이 있는 영역 틀을 추가하는 함수
		void AddDivider(const FAnchors& anchors, const FMargin& offsets) const; // 금색 구분선을 추가하는 함수
		UImage* MakeImage(const FSlateBrush& brush) const; // 클릭되지 않는 이미지를 만드는 함수
		UTextBlock* MakeHint(const FText& text, FName name = NAME_None) const; // 안내 문구를 만드는 함수
	};

	void FInventoryStyler::StyleCommonWidgets() const
	{
		WindlessUI::StyleTree(widget);

		for (const TCHAR* name : { TEXT("Image"), TEXT("Image1") })
		{
			if (UImage* panel = Find<UImage>(name))
			{
				panel->SetBrush(WindlessUI::Box(FLinearColor(0.f, 0.f, 0.f, 0.35f), FLinearColor::Transparent));
				panel->SetColorAndOpacity(FLinearColor::White);
			}
		}

		WindlessUI::BodyText(Find<UTextBlock>(TEXT("TextBlock_139")));
		if (UImage* silhouette = Find<UImage>(TEXT("CharacterSilhouette")))
			silhouette->SetBrushTintColor(FSlateColor(WindlessUI::Alpha(WindlessUI::GoldDim, 0.2f)));
	}

	void FInventoryStyler::AddPageFrame() const
	{
		using namespace BagLayout;

		/* 배경 */
		Place(MakeImage(WindlessUI::Material(TEXT("MI_UI_PageBackdrop"))), FAnchors(0.f, 0.f, 1.f, 1.f), FMargin(0.f), FVector2D::ZeroVector, false, -2);

		/* 머리말 */
		UWidget* header = WindlessUI::Header(widget, LOCTEXT("HeaderSubtitle", "소지품"), LOCTEXT("HeaderTitle", "가방"));
		header->Rename(TEXT("WI_Header"));
		Place(header, FAnchors(0.f, 0.f), FMargin(Side, 36.f, 0.f, 0.f), FVector2D::ZeroVector, true);
		AddDivider(FAnchors(0.f, 0.f, 1.f, 0.f), FMargin(Side, 106.f, Side, 1.f));

		/* 키 안내 */
		TArray<TPair<FText, FText>> hints;
		hints.Emplace(LOCTEXT("KeyTab", "Tab"), LOCTEXT("HintClose", "닫기"));
		hints.Emplace(LOCTEXT("KeyF", "F"), LOCTEXT("HintEquip", "장착 / 퀵슬롯"));
		hints.Emplace(LOCTEXT("KeyR", "R"), LOCTEXT("HintRotate", "돌리기"));
		hints.Emplace(LOCTEXT("KeyQ", "Q"), LOCTEXT("HintDrop", "버리기"));
		hints.Emplace(LOCTEXT("KeyRightClick", "우클릭"), LOCTEXT("HintMenu", "메뉴"));
		Place(WindlessUI::KeyHints(widget, hints), FAnchors(0.f, 1.f), FMargin(Side, -28.f, 0.f, 0.f), FVector2D(0.f, 1.f), true);

		/* 게임 이름 */
		UTextBlock* mark = tree->ConstructWidget<UTextBlock>();
		mark->SetText(FText::AsCultureInvariant(TEXT("Windless")));
		WindlessUI::Text(mark, 9.f, 340, WindlessUI::Alpha(WindlessUI::GoldDim, 0.45f));
		Place(mark, FAnchors(1.f, 1.f), FMargin(-Side, -32.f, 0.f, 0.f), FVector2D(1.f, 1.f), true);
	}

	void FInventoryStyler::AddSectionFrames() const
	{
		using namespace BagLayout;

		AddFrame(0.f, EquipEnd, Side, Gap, LOCTEXT("SectionEquip", "장비"));
		AddFrame(EquipEnd, BagEnd, Gap, Gap, LOCTEXT("SectionBag", "가방 칸"));
		AddFrame(BagEnd, 1.f, Gap, Side, LOCTEXT("SectionStorage", "상자"));
	}

	void FInventoryStyler::PlaceDoll() const
	{
		using namespace BagLayout;

		if (UCanvasPanel* doll = Find<UCanvasPanel>(TEXT("DollCanvas")))
		{
			for (UPanelSlot* panelSlot : doll->GetSlots())
			{
				if (UCanvasPanelSlot* dollSlot = Cast<UCanvasPanelSlot>(panelSlot))
					dollSlot->SetPosition(dollSlot->GetPosition() - FVector2D(0.f, 80.f));
			}
		}

		if (USizeBox* dollBox = Find<USizeBox>(TEXT("SizeBox_Doll")))
		{
			dollBox->SetHeightOverride(630.f);
			dollBox->SetRenderTransformPivot(FVector2D(0.5f, 0.f));
			dollBox->SetRenderScale(FVector2D(DollScale, DollScale));
			Place(dollBox, FAnchors(EquipEnd * 0.5f, 0.f), FMargin((Side - Gap) * 0.5f, Top + 84.f, 0.f, 0.f), FVector2D(0.5f, 0.f), true);
		}
	}

	void FInventoryStyler::AddStatusRow() const
	{
		using namespace BagLayout;

		const FText labels[] = { LOCTEXT("StatHealth", "체력"), LOCTEXT("StatStamina", "스태미나"), LOCTEXT("StatChaos", "혼돈"), LOCTEXT("StatMoltStones", "탈피석") };

		UHorizontalBox* status = tree->ConstructWidget<UHorizontalBox>();
		for (int32 index = 0; index < UE_ARRAY_COUNT(labels); ++index)
		{
			UVerticalBox* item = tree->ConstructWidget<UVerticalBox>();
			item->AddChildToVerticalBox(WindlessUI::Caption(widget, labels[index]));

			UTextBlock* value = tree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), *FString::Printf(TEXT("WI_Stat%d"), index));
			value->SetText(FText::AsCultureInvariant(TEXT("-")));
			WindlessUI::Text(value, 17.f, 40, WindlessUI::Gold);
			item->AddChildToVerticalBox(value);

			UHorizontalBoxSlot* itemSlot = status->AddChildToHorizontalBox(item);
			itemSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		}

		AddDivider(FAnchors(0.f, 1.f, EquipEnd, 1.f), FMargin(Side + 20.f, -(Bottom + 84.f), Gap + 20.f, 1.f));
		Place(status, FAnchors(0.f, 1.f, EquipEnd, 1.f), FMargin(Side + 24.f, -(Bottom + 70.f), Gap + 24.f, 54.f), FVector2D::ZeroVector, false);
	}

	void FInventoryStyler::PlaceGrid() const
	{
		using namespace BagLayout;

		if (UItemGridWidget* grid = Find<UItemGridWidget>(TEXT("playerGrid")))
			grid->SetCellSize(CellSize);

		if (USizeBox* gridPanel = Find<USizeBox>(TEXT("GridPanel")))
		{
			gridPanel->ClearWidthOverride();
			gridPanel->ClearHeightOverride();
			gridPanel->ClearMinDesiredWidth();
			gridPanel->ClearMinDesiredHeight();
			Place(gridPanel, FAnchors((EquipEnd + BagEnd) * 0.5f, 0.f), FMargin(0.f, GridTop, 0.f, 0.f), FVector2D(0.5f, 0.f), true);
		}
	}

	void FInventoryStyler::AddDetailArea() const
	{
		using namespace BagLayout;

		/* 제목 */
		Place(WindlessUI::Caption(widget, LOCTEXT("SectionDetail", "설명")), FAnchors(EquipEnd, 0.f), FMargin(Gap + 20.f, DetailTop - 22.f, 0.f, 0.f), FVector2D::ZeroVector, true);
		AddDivider(FAnchors(EquipEnd, 0.f, BagEnd, 0.f), FMargin(Gap + 20.f, DetailTop - 2.f, Gap + 20.f, 1.f));

		/* 아이콘 */
		Place(MakeImage(WindlessUI::Tile(0.04f, 0.45f)), FAnchors(EquipEnd, 0.f), FMargin(Gap + 24.f, DetailTop + 12.f, 84.f, 84.f), FVector2D::ZeroVector, false);
		UImage* detailIcon = tree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("WI_DetailIcon"));
		detailIcon->SetVisibility(ESlateVisibility::Collapsed);
		Place(detailIcon, FAnchors(EquipEnd, 0.f), FMargin(Gap + 30.f, DetailTop + 18.f, 72.f, 72.f), FVector2D::ZeroVector, false);

		/* 안내 문구 */
		UTextBlock* detailHint = MakeHint(LOCTEXT("DetailHint", "아이템에 마우스를 올리면 여기에 정보가 나옵니다."), TEXT("WI_DetailHint"));
		Place(detailHint, FAnchors(EquipEnd, 0.f), FMargin(Gap + 128.f, DetailTop + 14.f, 0.f, 0.f), FVector2D::ZeroVector, true);

		/* 설명 */
		UBorder* detail = tree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("WI_Detail"));
		detail->SetBrushColor(FLinearColor::Transparent);
		detail->SetPadding(FMargin(0.f));
		detail->SetVisibility(ESlateVisibility::HitTestInvisible);
		Place(detail, FAnchors(EquipEnd, 0.f, BagEnd, 1.f), FMargin(Gap + 128.f, DetailTop + 8.f, Gap + 20.f, Bottom + 12.f), FVector2D::ZeroVector, false);
	}

	void FInventoryStyler::PlaceStorageArea() const
	{
		using namespace BagLayout;

		UTextBlock* chestHint = MakeHint(LOCTEXT("StorageHint", "열어 둔 상자가 없습니다."));
		Place(chestHint, FAnchors(BagEnd, 0.f), FMargin(Gap + 20.f, Top + 52.f, 0.f, 0.f), FVector2D::ZeroVector, true);

		if (UWidget* storageBox = Find<UWidget>(TEXT("HorizontalBox")))
		{
			if (UCanvasPanelSlot* storageSlot = Cast<UCanvasPanelSlot>(storageBox->Slot))
			{
				storageSlot->SetAnchors(FAnchors(BagEnd, 0.f, 1.f, 1.f));
				storageSlot->SetOffsets(FMargin(Gap, Top + 46.f, Side, Bottom + 12.f));
			}
		}

		for (const TCHAR* name : { TEXT("EquipOverlay"), TEXT("InventoryOverlay") }) // 사용하지 않는 영역 숨기기
		{
			if (UWidget* overlay = Find<UWidget>(name))
				overlay->SetVisibility(ESlateVisibility::Collapsed);
		}
	}

	void FInventoryStyler::Place(UWidget* child, const FAnchors& anchors, const FMargin& offsets, const FVector2D& alignment, bool bAutoSize, int32 zOrder) const
	{
		UCanvasPanelSlot* slot = root->AddChildToCanvas(child);
		slot->SetAnchors(anchors);
		slot->SetOffsets(offsets);
		slot->SetAlignment(alignment);
		slot->SetAutoSize(bAutoSize);
		slot->SetZOrder(zOrder);
	}

	void FInventoryStyler::AddFrame(float from, float to, float left, float right, const FText& title) const
	{
		using namespace BagLayout;

		Place(MakeImage(WindlessUI::Box(FLinearColor(0.f, 0.f, 0.f, 0.38f), WindlessUI::Alpha(WindlessUI::GoldDim, 0.35f))),
			FAnchors(from, 0.f, to, 1.f), FMargin(left, Top, right, Bottom), FVector2D::ZeroVector, false, -1);
		Place(WindlessUI::Caption(widget, title), FAnchors(from, 0.f), FMargin(left + 20.f, Top + 14.f, 0.f, 0.f), FVector2D::ZeroVector, true);
		AddDivider(FAnchors(from, 0.f, to, 0.f), FMargin(left + 20.f, Top + 36.f, right + 20.f, 1.f));
	}

	void FInventoryStyler::AddDivider(const FAnchors& anchors, const FMargin& offsets) const
	{
		Place(MakeImage(WindlessUI::Material(TEXT("MI_UI_DividerGold"))), anchors, offsets, FVector2D::ZeroVector, false);
	}

	UImage* FInventoryStyler::MakeImage(const FSlateBrush& brush) const
	{
		UImage* image = tree->ConstructWidget<UImage>();
		image->SetBrush(brush);
		image->SetVisibility(ESlateVisibility::HitTestInvisible);
		return image;
	}

	UTextBlock* FInventoryStyler::MakeHint(const FText& text, FName name) const
	{
		UTextBlock* hint = tree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), name);
		hint->SetText(text);
		WindlessUI::Text(hint, 11.f, 0, WindlessUI::Alpha(WindlessUI::GoldDim, 0.6f));
		return hint;
	}
}

void WindlessInventoryStyle::Apply(UUserWidget* widget)
{
	UWidgetTree* tree = widget ? widget->WidgetTree.Get() : nullptr;
	if (!tree || tree->FindWidget(TEXT("WI_Header"))) // 이미 꾸민 화면이면 무시
		return;

	FInventoryStyler styler;
	styler.widget = widget;
	styler.tree = tree;
	styler.root = Cast<UCanvasPanel>(tree->RootWidget);
	styler.StyleCommonWidgets();

	UImage* dimmer = styler.Find<UImage>(TEXT("Dimmer"));
	if (!styler.root || !dimmer || dimmer->GetVisibility() == ESlateVisibility::Collapsed)
		return;

	if (UCanvasPanelSlot* dimmerSlot = Cast<UCanvasPanelSlot>(dimmer->Slot))
		dimmerSlot->SetZOrder(-3);

	styler.AddPageFrame();
	styler.AddSectionFrames();
	styler.PlaceDoll();
	styler.AddStatusRow();
	styler.PlaceGrid();
	styler.AddDetailArea();
	styler.PlaceStorageArea();
}

#undef LOCTEXT_NAMESPACE