#pragma once

#include "ChessCard.h"

class Card_ROK : public ChessCard
{
protected:
	virtual bool IsInPieceRange(int dv, int dh) const;              // Rook shape: same row or same column

	virtual void ApplyChessAction(Grid * pGrid, Player * pPlayer);  // Sends the clicked player to cell 1

public:
	Card_ROK(const CellPosition & pos);
	virtual Card* Clone() const override;
	virtual ~Card_ROK(); 
};
