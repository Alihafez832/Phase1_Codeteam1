#include "Card_NYT.h"

#include "Grid.h"
#include "Player.h"
#include "Input.h"
#include "Output.h"

Card_NYT::Card_NYT(const CellPosition & pos) : ChessCard(pos) 
{
	cardCode = "NYT"; 
}

Card_NYT::~Card_NYT()
{
}

bool Card_NYT::IsInPieceRange(int dv, int dh) const
{
	// "L" shape: 1 row and 2 columns away, OR 2 rows and 1 column away
	return (dv == 1 && dh == 2) || (dv == 2 && dh == 1);
}

void Card_NYT::ApplyChessAction(Grid * pGrid, Player * pPlayer)
{
	Input * pInput = pGrid->GetInput();
	Output * pOutput = pGrid->GetOutput();

	// if players are alive
	Player * playersInRange[MaxPlayerCount];
	int count = pGrid->GetPlayersInCardRange(this, playersInRange);
	bool rangeHasPlayers = (count > 0);

	// diuble click
	for (int clickNum = 1; clickNum <= 2; clickNum++)
	{
		Player * pTarget = NULL;
		bool validClick = false;

		
		while (!validClick)
		{
			pOutput->PrintMessage("Knight (click " + to_string(clickNum) + " of 2): Click on a cell inside the highlighted range ...");
			CellPosition clickedCell = pInput->GetCellClicked();

			if (!IsInRange(clickedCell))     
				continue;

			pTarget = pGrid->GetPlayerAtCell(clickedCell, pPlayer); // NULL if no alive player

			if (pTarget !=  NULL)             
				validClick = true;
			else if (!rangeHasPlayers)       
				validClick = true;
			
		}

		// Give the bonus (only if there is a player on the clicked cell)
		if (pTarget != NULL)
			GiveBonus(pGrid, pTarget);
	}

	pOutput-> ClearStatusBar();
}

void Card_NYT::GiveBonus(Grid * pGrid, Player * pTarget)
{
	Input * pInput = pGrid->GetInput();
	Output * pOutput = pGrid->GetOutput();

	int choice = 0;
	while (choice != 1 && choice != 2)
	{
		pOutput->PrintMessage("Knight: Enter 1 for an extra life, or 2 for +25% health, then press Enter ...");
		choice = pInput->GetInteger(pOutput);
	}

	if (choice == 1)
		pTarget->AddExtraLife();                         
	else
		pTarget->IncreaseHealth(pTarget->GetHealth() / 4); 
}
Card* Card_NYT::Clone() const
{
	return new Card_NYT(*this);
}