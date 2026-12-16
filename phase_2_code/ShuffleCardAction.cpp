
#include "ShuffleCardAction.h"
#include "Grid.h"
#include "Card.h"
#include "Output.h"
#include <cstdlib>

ShuffleCardAction::ShuffleCardAction(
    ApplicationManager* pApp)
    : Action(pApp)
{
    isValid = false;
}

void ShuffleCardAction::ReadActionParameters()
{
    isValid = false;

    Grid* pGrid = pManager->GetGrid();

    Card* pSelectedCard = pGrid->GetSelectedCard();

   
    if (pSelectedCard == NULL)
    {
        pGrid->PrintErrorMessage(
            "No card selected. Click to continue.");

        return;
    }

    
    CellPosition validPositions[
        NumVerticalCells * NumHorizontalCells];

    int validCount = 0;

    for (int i = 1;
        i <= NumVerticalCells * NumHorizontalCells;
        i++)
    {
        CellPosition candidate(i);

        
        if (candidate.GetCellNum() ==
            pSelectedCard->GetPosition().GetCellNum())
        {
            continue;
        }

        
        if (pGrid->GetCardInCell(candidate) != NULL)
        {
            continue;
        }

       
        if (!pSelectedCard->IsValidPosition(candidate))
        {
            continue;
        }

       
        validPositions[validCount] = candidate;

        validCount++;
    }

    if (validCount == 0)
    {
        pGrid->PrintErrorMessage(
            "No valid destination available.");

        return;
    }

    
    int randomIndex = rand() % validCount;

    destination = validPositions[randomIndex];

    isValid = true;
}

void ShuffleCardAction::Execute()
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
            "Unable to shuffle the card.");

        return;
    }

   
    pGrid->SetSelectedCard(destination);

    pGrid->GetOutput()->PrintMessage(
        "Card shuffled successfully.");
}

ShuffleCardAction::~ShuffleCardAction()
{
}

