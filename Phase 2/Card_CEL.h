#pragma once
#include"NormalCard.h"
class Card_CEL:public NormalCard
{

	CellPosition destination;
public:
	Card_CEL(const CellPosition& pos);
	void SetDestination(const CellPosition& dest);
	virtual void ReadCardInputs(Grid* pGrid);
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual ~Card_CEL();
	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& Infile);
	virtual Card* Clone() const override;
	virtual bool IsValidPosition(
		const CellPosition& pos) const override;
};

