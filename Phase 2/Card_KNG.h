#pragma once

#include "ChessCard.h"


class Card_KNG : public ChessCard
{
protected:
	virtual bool IsInPieceRange(int dv, int dh) const;              // King shape: one step in any direction

	virtual void ApplyChessAction(Grid * pGrid, Player * pPlayer);  // Kills all players in range

public:
	Card_KNG(const CellPosition & pos); // A Constructor takes card position

	virtual ~Card_KNG(); // A Virtual Destructor
	virtual Card* Clone() const override;
};
