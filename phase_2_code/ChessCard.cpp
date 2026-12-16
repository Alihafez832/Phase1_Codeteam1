
#include "ChessCard.h"

#include "Grid.h"
#include "Cell.h"
#include "Player.h"
#include "Input.h"
#include "Output.h"
#include <cstdlib> 

ChessCard::ChessCard(const CellPosition& pos) : Card(pos)
{
}

bool ChessCard::IsInRange(const CellPosition& cellPos) const
{
	// A cell outside the grid is never in range
	if (!cellPos.IsValidCell())
		return false;

	// Distance in rows (dv) and columns (dh) between the cell and the card
	int dv = abs(cellPos.VCell() - position.VCell());
	int dh = abs(cellPos.HCell() - position.HCell());

	// The card's own cell is never in its range
	if (dv == 0 && dh == 0)
		return false;

	// Ask the actual chess card (KNG, QUN, ...) about its shape
	return IsInPieceRange(dv, dh);
}

bool ChessCard::IsPlayerAffected(Player* pPlayer) const
{
	// A dead player (no lives) is not affected by any card
	if (pPlayer->GetLives() <= 0)
		return false;

	// Affected only if the player's cell is in the card range
	return IsInRange(pPlayer->GetCell()->GetCellPosition());
}

void ChessCard::Apply(Grid* pGrid, Player* pPlayer)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	// 1- Highlight all cells of the card range
	pGrid->HighlightCardRange(this);

	// 2- Wait for a mouse click before applying the action
	pOutput->PrintMessage("Chess card " + cardCode + ": its range is highlighted. Click to apply it ...");
	int x, y;
	pInput->GetPointClicked(x, y);
	pOutput->ClearStatusBar();

	// 3- Do the action of this specific chess card (virtual)
	ApplyChessAction(pGrid, pPlayer);

	// 4- Remove the highlight
	pGrid->ClearHighlights();
}

color ChessCard::GetCellColor()
{
	return UI.CellColor_HasChessCard;
}

ChessCard::~ChessCard()
{
}
void ChessCard::Save(ofstream& OutFile)
{
	Card::Save(OutFile);

	OutFile << endl;
}