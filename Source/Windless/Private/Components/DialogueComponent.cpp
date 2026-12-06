#include "Components/DialogueComponent.h"
#include "Dialogue/DialogueWidget.h"
#include "Dialogue/CharacterDialogueTypes.h"
#include "EnhancedInputComponent.h"
#include "Engine/DataTable.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Windless/DebugMacro.h"

UDialogueComponent::UDialogueComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UDialogueComponent::BindDialogueInputs(UEnhancedInputComponent* enhancedInputComponent)
{
	if (!enhancedInputComponent)
		return;

	if (advanceDialogueAction)
		enhancedInputComponent->BindAction(advanceDialogueAction, ETriggerEvent::Started, this, &UDialogueComponent::AdvanceDialogue);
}

void UDialogueComponent::StartDialogue(UDataTable* dialogueTable)
{
	if (bDialogueActive || !dialogueTable || !ownerPawn)
		return;

	if (!dialogueWidget && dialogueWidgetClass)
	{
		APlayerController* playerController = Cast<APlayerController>(ownerPawn->GetController());
		if (playerController)
		{
			dialogueWidget = CreateWidget<UDialogueWidget>(playerController, dialogueWidgetClass);
			if (dialogueWidget)
				dialogueWidget->AddToViewport(10);
		}
	}

	if (!dialogueWidget)
		return;

	currentTable = dialogueTable;
	lineRowNames = dialogueTable->GetRowNames();
	lineRowNames.Sort([](const FName& A, const FName& B) { return A.ToString() < B.ToString(); });

	if (lineRowNames.Num() == 0)
		return;

	currentLineIndex = 0;
	bDialogueActive = true;

	onDialogueActiveChanged.Broadcast(true);
	dialogueWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
	ShowCurrentLine();
}

void UDialogueComponent::BeginPlay()
{
	Super::BeginPlay();
	ownerPawn = Cast<APawn>(GetOwner());
}

void UDialogueComponent::AdvanceDialogue()
{
	if (!bDialogueActive)
		return;

	++currentLineIndex;
	if (lineRowNames.IsValidIndex(currentLineIndex))
		ShowCurrentLine();
	else
		EndDialogue();
}

void UDialogueComponent::ShowCurrentLine()
{
	if (!currentTable || !dialogueWidget || !lineRowNames.IsValidIndex(currentLineIndex))
		return;

	const FName rowName = lineRowNames[currentLineIndex];
	const FDialogueLine* line = currentTable->FindRow<FDialogueLine>(rowName, TEXT("ShowCurrentLine"));
	if (line)
		dialogueWidget->SetLine(line->speakerName, line->dialogueText);
}

void UDialogueComponent::EndDialogue()
{
	bDialogueActive = false;

	if (dialogueWidget)
		dialogueWidget->SetVisibility(ESlateVisibility::Collapsed);

	onDialogueActiveChanged.Broadcast(false);

	UE_LOG(LogWindless, Log, TEXT("대화 종료"));
	onDialogueFinished.Broadcast();
}