
#pragma once

#include "Card.h"

class ChessCard : public Card
{
protected:
	virtual bool IsInPieceRange(int dv, int dh) const = 0;
	virtual void Save(ofstream& OutFile) override;
	virtual void ApplyChessAction(Grid* pGrid, Player* pPlayer) = 0;

public:
	ChessCard(const CellPosition& pos); 

	bool IsInRange(const CellPosition& cellPos) const; // Is this cell in the card range?

	bool IsPlayerAffected(Player* pPlayer) const;      // Is this player alive AND in the card range?

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Same steps for all chess cards

	virtual color GetCellColor();                       // All chess cards have the same color

	virtual ~ChessCard(); // A Virtual Destructor
};