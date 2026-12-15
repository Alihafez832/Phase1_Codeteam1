#include "Card_ROK.h"

#include "Grid.h"
#include "Player.h"
#include "Input.h"
#include "Output.h"

Card_ROK::Card_ROK(const CellPosition & pos) : ChessCard(pos) 
{
	cardCode = "ROK"; 
}

Card_ROK::~Card_ROK()
{
}

bool Card_ROK::IsInPieceRange(int dv, int dh) const
{
	// Same row (dv == 0) OR same column (dh == 0)
	return (dv == 0 || dh == 0);
}

void Card_ROK::ApplyChessAction(Grid * pGrid, Player * pPlayer)
{
	Input * pInput = pGrid->GetInput();
	Output * pOutput = pGrid->GetOutput();

	// 1- If no (alive) player is in the range, there is no one to choose
	Player * playersInRange[MaxPlayerCount];
	int count = pGrid->GetPlayersInCardRange(this, playersInRange);
	if (count == 0)
	{
		pGrid->PrintErrorMessage("Rook: No players in the card range. Click to continue ...");
		return;
	}

	// 2- Keep asking until the user clicks a cell that is in range AND has a player
	Player * pTarget = NULL;
	while (pTarget == NULL)
	{
		pOutput->PrintMessage("Rook: Click on a player inside the highlighted range to send him to cell 1 ...");
		CellPosition clickedCell = pInput->GetCellClicked();

		if (IsInRange(clickedCell))                                
			pTarget = pGrid->GetPlayerAtCell(clickedCell, pPlayer); 
	}

	// 3- Send the chosen player to cell 1 (NOT killed: lives and health stay the same)
	CellPosition firstCell(NumVerticalCells - 1, 0);
	pGrid->UpdatePlayerCell(pTarget, firstCell);

	pOutput->ClearStatusBar();
}
Card* Card_ROK::Clone() const
{
	return new Card_ROK(*this);
}