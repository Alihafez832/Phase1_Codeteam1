
#include "MoveCardAction.h"
#include "Grid.h"
#include "Card.h"
#include "Input.h"
#include "Output.h"

MoveCardAction::MoveCardAction(
    ApplicationManager* pApp)
    : Action(pApp)
{
    isValid = false;
}

void MoveCardAction::ReadActionParameters()
{
    isValid = false;

    Grid* pGrid = pManager->GetGrid();
    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();

    Card* pSelectedCard = pGrid->GetSelectedCard();

    
    if (pSelectedCard == NULL)
    {
        pGrid->PrintErrorMessage(
            "No card selected. Click to continue.");

        return;
    }

    
    pOutput->PrintMessage(
        "Move Card: Click on the destination cell.");

    destination = pInput->GetCellClicked();

    
    if (!destination.IsValidCell())
    {
        pGrid->PrintErrorMessage(
            "Invalid destination cell.");

        return;
    }

    
    if (destination.GetCellNum() ==
        pSelectedCard->GetPosition().GetCellNum())
    {
        pGrid->PrintErrorMessage(
            "The card is already in this cell.");

        return;
    }

    
    if (pGrid->GetCardInCell(destination) != NULL)
    {
        pGrid->PrintErrorMessage(
            "Destination already contains a card.");

        return;
    }

    
    if (!pSelectedCard->IsValidPosition(destination))
    {
        pGrid->PrintErrorMessage(
            "Card cannot be moved to this cell.");

        return;
    }

    isValid = true;
}

void MoveCardAction::Execute()
{
    ReadActionParameters();

    if (!isValid)
        return;

    Grid* pGrid = pManager->GetGrid();

    Card* pCard = pGrid->GetSelectedCard();

    CellPosition oldPosition = pCard->GetPosition();

    
    pGrid->RemoveCardFromCell(oldPosition);

   
    pCard->SetPosition(destination);

   
    if (!pGrid->AddCardToCell(pCard))
    {
       
        pCard->SetPosition(oldPosition);

        pGrid->AddCardToCell(pCard);

        pGrid->SetSelectedCard(oldPosition);

        pGrid->PrintErrorMessage(
            "Unable to move the card.");

        return;
    }

   
    pGrid->SetSelectedCard(destination);

    pGrid->GetOutput()->PrintMessage(
        "Card moved successfully.");
}

MoveCardAction::~MoveCardAction()
{
}

