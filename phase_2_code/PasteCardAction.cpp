
#include "PasteCardAction.h"
#include "Grid.h"
#include "Card.h"
#include "Input.h"
#include "Output.h"

PasteCardAction::PasteCardAction(
    ApplicationManager* pApp)
    : Action(pApp)
{
    isValid = false;
}

void PasteCardAction::ReadActionParameters()
{
    isValid = false;

    Grid* pGrid = pManager->GetGrid();
    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();

    Card* pClipboard = pGrid->GetClipboard();

    if (pClipboard == NULL)
    {
        pGrid->PrintErrorMessage(
            "Clipboard is empty. Click to continue.");

        return;
    }

    pOutput->PrintMessage(
        "Click on the destination cell:");

    destination = pInput->GetCellClicked();

    if (!destination.IsValidCell())
    {
        pGrid->PrintErrorMessage(
            "Invalid destination cell.");

        return;
    }

    if (pGrid->GetCardInCell(destination) != NULL)
    {
        pGrid->PrintErrorMessage(
            "Destination already contains a card.");

        return;
    }

    if (!pClipboard->IsValidPosition(destination))
    {
        pGrid->PrintErrorMessage(
            "Card cannot be placed in this cell.");

        return;
    }

    if (pClipboard->GetCardCode() == "KNG" &&
        pGrid->CountCardsByCode("KNG") >= 2)
    {
        pGrid->PrintErrorMessage(
            "Maximum two King cards are allowed.");

        return;
    }

    isValid = true;
}

void PasteCardAction::Execute()
{
    ReadActionParameters();

    if (!isValid)
        return;

    Grid* pGrid = pManager->GetGrid();
    
    Card* pNewCard = pGrid->GetClipboard()->Clone();
    pNewCard->AssignNewID();
    pNewCard->SetPosition(destination);

    if (!pGrid->AddCardToCell(pNewCard))
    {
        delete pNewCard;

        pGrid->PrintErrorMessage(
            "Unable to paste the card.");

        return;
    }

    pGrid->GetOutput()->PrintMessage(
        "Card pasted successfully.");
}

PasteCardAction::~PasteCardAction()
{
}
