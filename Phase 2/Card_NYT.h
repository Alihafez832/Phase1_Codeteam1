#pragma once

#include "ChessCard.h"

class Card_NYT : public ChessCard
{
	void GiveBonus(Grid * pGrid, Player * pTarget); // Asks for the bonus type then gives it to pTarget

protected:
	virtual bool IsInPieceRange(int dv, int dh) const;              // Knight shape: "L"

	virtual void ApplyChessAction(Grid * pGrid, Player * pPlayer);  // Two clicks, a bonus for each

public:
	Card_NYT(const CellPosition & pos);
	virtual Card* Clone() const override;
	virtual ~Card_NYT(); 
};
