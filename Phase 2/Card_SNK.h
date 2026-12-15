#pragma once
#include "NormalCard.h"
class Card_SNK :public NormalCard {
	int rows;
public:
	Card_SNK(const CellPosition& pos);
	void SetRows(int rows);
	virtual void ReadCardInputs(Grid* pGrid);
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual bool IsValidPosition(const CellPosition& pos)const;
	virtual ~Card_SNK();
	virtual void Save(ofstream& OutFile);
	virtual Card* Clone() const override;
	virtual void Load(ifstream& Infile);
};


