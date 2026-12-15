#include "Card_CRD.h"

Card_CRD::Card_CRD(const CellPosition& pos) :NormalCard(pos)
{
	cardCode = "CRD";
	next = true;
}

void Card_CRD::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("new card_CRD! type the direction (next or previous) then press ENTER...");
	string direction = pInput->GetString(pOutput);
	while (direction != "next" && direction != "previous") {
		pOutput->PrintMessage("Invalid! type exactly (next) or (previous) then click ENTER...");
		direction = pInput->GetString(pOutput);
	}
	next = (direction == "next");
	pOutput->ClearStatusBar();
}

void Card_CRD::Apply(Grid* pGrid, Player* pPlayer)
{
	string dir = next ? "next" : "previous";
	pGrid->PrintErrorMessage("you have reached a card: <" + cardCode + ", " + dir + ">.click to continue...");
	CellPosition currentPos = pPlayer->GetCell()->GetCellPosition();
	Card* pTarget;
	if (next)
		pTarget = pGrid->GetNextCard(currentPos);
	else
		pTarget = pGrid->GetPreviousCard(currentPos);
	if (pTarget == NULL)
		return;
	pGrid->UpdatePlayerCell(pPlayer, pTarget->GetPosition());
	if (next)
		pTarget->Apply(pGrid, pPlayer);

}

Card_CRD::~Card_CRD()
{
}

void Card_CRD::Save(ofstream& OutFile)
{
	Card::Save(OutFile);
	OutFile << " " << (next ? "next" : "previous") << endl;
}

void Card_CRD::Load(ifstream& Infile)
{
	string direction;

	if (!(Infile >> direction) ||
		(direction != "next" &&
			direction != "previous"))
	{
		Infile.setstate(ios::failbit);
		return;
	}

	next = (direction == "next");
}
Card* Card_CRD::Clone() const
{
	return new Card_CRD(*this);
}