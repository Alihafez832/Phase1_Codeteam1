#pragma once
#include "NormalCard.h"

class Card_BNS:public NormalCard
{
	bool giveLives;
	int amount;
public:
	Card_BNS(const CellPosition& pos);
	virtual void ReadCardInputs(Grid* pGrid);
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual~Card_BNS();
	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& Infile);
	virtual Card* Clone() const override;
};

