#include "Card_QUN.h"

#include "Grid.h"
#include "Player.h"

Card_QUN::Card_QUN(const CellPosition & pos) : ChessCard(pos) 
{
	cardCode = "QUN"; 
}

Card_QUN::~Card_QUN()
{
}

bool Card_QUN::IsInPieceRange(int dv, int dh) const
{
	return (dv == 0 || dh == 0 || dv == dh);
}

void Card_QUN::ApplyChessAction(Grid * pGrid, Player * pPlayer)
{
	// 1- Ask the grid for all (alive) players inside the card range
	Player * playersInRange[MaxPlayerCount];
	int count = pGrid->GetPlayersInCardRange(this, playersInRange);

	// 2- Decrease the health of each one by 25 (the player kills himself if his health reaches 0)
	for (int i = 0; i < count; i++)
		playersInRange[i]->DecreaseHealth(pGrid, 25);

	pGrid->PrintErrorMessage("Queen: " + to_string(count) + " player(s) lost 25 health. Click to continue ...");
}
Card* Card_QUN::Clone() const
{
	return new Card_QUN(*this);
}