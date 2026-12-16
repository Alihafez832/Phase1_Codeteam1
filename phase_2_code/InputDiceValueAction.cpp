#include "InputDiceValueAction.h"
#include "Grid.h"
#include "Player.h"
#include "Input.h"
#include "Output.h"

InputDiceValueAction::InputDiceValueAction(ApplicationManager* pApp)
    : Action(pApp)
{
}

void InputDiceValueAction::ReadActionParameters()
{
    Grid* pGrid = pManager->GetGrid();

    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();

    pOutput->PrintMessage("Enter dice value (1-6): ");

    diceNumber = pInput->GetInteger(pOutput);
    pOutput->ClearStatusBar();
}

void InputDiceValueAction::Execute()
{
    // 1. Get the Grid pointer
    Grid* pGrid = pManager->GetGrid();

    // 2. Check whether the game has already ended
    if (pGrid->GetEndGame())
    {
        pGrid->PrintErrorMessage("The game has already ended!");
        return;
    }
    Player* pPlayer = pGrid->GetCurrentPlayer();
    if (pPlayer->MustSkipNextRoll()) {
        pPlayer->SetSkipNextRoll(false);
        pGrid->PrintErrorMessage("This player skips his roll, click to continue...");
        pGrid->AdvanceCurrentPlayer();
        return;
    }
    // 3. Read the dice value entered by the user
    ReadActionParameters();

    // 4. Validate the entered dice value
    if (diceNumber < 1 || diceNumber > 6)
    {
        pGrid->PrintErrorMessage("Invalid dice value! Enter a number from 1 to 6.");
        return;
    }

    // 5. Get the current player
    Player* pCurrentPlayer = pGrid->GetCurrentPlayer();

    // 6. Move the current player
    pCurrentPlayer->Move(pGrid, diceNumber);

    // 7. Advance to the next player if the game has not ended
    if (!pGrid->GetEndGame())
    {
        if (pCurrentPlayer->HasExtraRoll())
            pCurrentPlayer->SetExtraRoll(false);
        else
            pGrid->AdvanceCurrentPlayer();
    }
}

InputDiceValueAction::~InputDiceValueAction()
{
}