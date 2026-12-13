#pragma once
#include "NormalCard.h"

class Card_CRD:public NormalCard
{
	bool next;
public:
	Card_CRD(const CellPosition& pos);
	virtual void ReadCardInputs(Grid* pGrid);
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual~Card_CRD();
};

