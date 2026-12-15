#include "Card_SNK.h"

Card_SNK::Card_SNK(const CellPosition& pos):NormalCard(pos)
{
	cardCode = "SNK";
	rows = 0;
}

void Card_SNK::SetRows(int rows)
{
	if (rows > 0 )
		this->rows = rows;
}

void Card_SNK::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid ->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("New card_snk: enter its number of rows...");
	int r = pInput->GetInteger(pOutput);
	while (r <= 0) {
		pOutput->PrintMessage("invalid! rows must be greater than 0...");
		r = pInput->GetInteger(pOutput);
	}
	SetRows(r);
	pOutput->ClearStatusBar();
}

void Card_SNK::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("you have reached a card: <" + cardCode + ", rows = " + to_string(rows) + ">. click to continue...");
	CellPosition pos = pPlayer->GetCell()->GetCellPosition();
	int newRow = pos.VCell() + rows;
	if (newRow > NumVerticalCells - 1)
		newRow = NumVerticalCells - 1;
	CellPosition newPos(newRow, pos.HCell());
	pGrid->UpdatePlayerCell(pPlayer, newPos);
}

bool Card_SNK::IsValidPosition(const CellPosition& pos) const
{
	return Card::IsValidPosition(pos) && pos.VCell() != (NumVerticalCells - 1);
}

Card_SNK::~Card_SNK()
{
}

void Card_SNK::Save(ofstream& OutFile)
{
	Card::Save(OutFile);
	OutFile << " " << rows << endl;
}

void Card_SNK::Load(ifstream& Infile)
{
	int r = 0;

	if (!(Infile >> r) || r <= 0)
	{
		Infile.setstate(ios::failbit);
		return;
	}

	SetRows(r);
}
Card* Card_SNK::Clone() const
{
	return new Card_SNK(*this);
}