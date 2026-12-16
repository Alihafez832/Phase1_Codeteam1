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
	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& Infile);
	virtual Card* Clone() const override;
};

