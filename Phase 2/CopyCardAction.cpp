
#include "CopyCardAction.h"
#include "Grid.h"
#include "Card.h"
#include "Output.h"

CopyCardAction::CopyCardAction(
    ApplicationManager* pApp)
    : Action(pApp)
{
    isValid = false;
}

void CopyCardAction::ReadActionParameters()
{
    isValid = false;

    Grid* pGrid = pManager->GetGrid();

    if (pGrid->GetSelectedCard() == NULL)
    {
        pGrid->PrintErrorMessage(
            "No card selected. Click to continue.");

        return;
    }

    isValid = true;
}

void CopyCardAction::Execute()
{
    ReadActionParameters();

    if (!isValid)
        return;

    Grid* pGrid = pManager->GetGrid();

    Card* pSelectedCard = pGrid->GetSelectedCard();

    Card* pCopiedCard = pSelectedCard->Clone();

    pGrid->SetClipboard(pCopiedCard);

    pGrid->GetOutput()->PrintMessage(
        "Card copied successfully.");
}

CopyCardAction::~CopyCardAction()
{
}

