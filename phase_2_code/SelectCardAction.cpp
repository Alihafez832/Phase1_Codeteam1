
#include "SelectCardAction.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"

SelectCardAction::SelectCardAction(
    ApplicationManager* pApp)
    : Action(pApp)
{
    isValid = false;
}

void SelectCardAction::ReadActionParameters()
{
    isValid = false;

    Grid* pGrid = pManager->GetGrid();
    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();

    while (true)
    {
        pOutput->PrintMessage(
            "Click a card to select it, or press q to quit.");

        if (!pInput->GetCellClickedOrQuit(cardPosition))
        {
            pOutput->ClearStatusBar();
            return;
        }

        if (!cardPosition.IsValidCell())
            continue;

        if (pGrid->GetCardInCell(cardPosition) != NULL)
        {
            isValid = true;
            return;
        }
    }
}

void SelectCardAction::Execute()
{
    ReadActionParameters();

    if (!isValid)
        return;

    Grid* pGrid = pManager->GetGrid();

    pGrid->SetSelectedCard(cardPosition);

    pGrid->GetOutput()->PrintMessage(
        "Card selected successfully.");
}

SelectCardAction::~SelectCardAction()
{
}

