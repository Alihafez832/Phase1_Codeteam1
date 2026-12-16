#pragma once

#include "ChessCard.h"

class Card_QUN : public ChessCard
{
protected:
	virtual bool IsInPieceRange(int dv, int dh) const;              // Queen shape: row, column, or diagonal

	virtual void ApplyChessAction(Grid * pGrid, Player * pPlayer);  // -25 health for each player in range

public:
	Card_QUN(const CellPosition & pos);

	virtual ~Card_QUN();

	virtual Card* Clone() const override;
};
