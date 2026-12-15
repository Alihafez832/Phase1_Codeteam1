#pragma once
#include "NormalCard.h"

class Card_MOV:public NormalCard
{
	bool forward;
public:
	Card_MOV(const CellPosition& pos);
	virtual void ReadCardInputs(Grid* pGrid);
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual~Card_MOV();
	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& Infile);
	virtual Card* Clone() const override;
};

