#include "Card_KNG.h"

#include "Grid.h"
#include "Player.h"

Card_KNG::Card_KNG(const CellPosition & pos) : ChessCard(pos) 
{
	cardCode = "KNG"; 
}

Card_KNG::~Card_KNG()
{
}

bool Card_KNG::IsInPieceRange(int dv, int dh) const
{
	return (dv <= 1 && dh <= 1);
}

void Card_KNG::ApplyChessAction(Grid * pGrid, Player * pPlayer)
{
	// 1- Ask the grid for all (alive) players inside the card range
	Player * playersInRange[MaxPlayerCount];
	int count = pGrid->GetPlayersInCardRange(this, playersInRange);

	// 2- Kill each one of them
	for (int i = 0; i < count; i++)
		playersInRange[i]->Kill(pGrid);

	pGrid->PrintErrorMessage("King: " + to_string(count) + " player(s) killed. Click to continue ...");
}
Card* Card_KNG::Clone() const
{
	return new Card_KNG(*this);
}