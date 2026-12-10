#include "NewGameAction.h"
#include "Grid.h"

NewGameAction::NewGameAction(ApplicationManager* pApp)
    : Action(pApp)
{
}

void NewGameAction::ReadActionParameters()
{
    // No input is required for starting a new game.
}

void NewGameAction::Execute()
{
    ReadActionParameters();

    Grid* pGrid = pManager->GetGrid();

    pGrid->Reset();
}

NewGameAction::~NewGameAction()
{
}