#pragma once
#include "NormalCard.h"
class Card_DIC:public NormalCard
{
	bool extraRoll;
public:
	Card_DIC(const CellPosition& pos);
	virtual void ReadCardInputs(Grid* pGrid);
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual~Card_DIC();
	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& Infile);
	virtual Card* Clone() const override;
};

