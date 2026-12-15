#include "RollDiceAction.h"

#include "Grid.h"
#include "Player.h"

#include <time.h> // used to in srand to generate random numbers with different seed

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{
	// no parameters to read from user
}

void RollDiceAction::Execute()
{
    ReadActionParameters();

    // 1. Get the Grid pointer
    Grid* pGrid = pManager->GetGrid();

    // 2. Check if the game has already ended
    if (pGrid->GetEndGame())
    {
        pGrid->PrintErrorMessage("The game has already ended!");
        return;
    }

    // 3. Generate a random dice number from 1 to 6
    static bool seeded = false;

    if (!seeded)
    {
        srand((unsigned int)time(NULL));
        seeded = true;
    }

    int diceNumber = 1 + rand() % 6;

    // 4. Get the current player
    Player* pCurrentPlayer = pGrid->GetCurrentPlayer();
    if (pCurrentPlayer->MustSkipNextRoll()) {
        pCurrentPlayer->SetSkipNextRoll(false);
        pGrid->PrintErrorMessage("this player skips his roll, click to continue...");
        pGrid->AdvanceCurrentPlayer();
        return;
    }
    // 5. Move the current player
    pCurrentPlayer->Move(pGrid, diceNumber);

    // 6. Advance to the next player if the game has not ended
    if (!pGrid->GetEndGame())
    {
        if (pCurrentPlayer->HasExtraRoll())
            pCurrentPlayer->SetExtraRoll(false);
        else
            pGrid->AdvanceCurrentPlayer();
    }

}

RollDiceAction::~RollDiceAction()
{
}
