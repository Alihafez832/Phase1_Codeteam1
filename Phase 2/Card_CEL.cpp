#include "Card_CEL.h"

Card_CEL::Card_CEL(const CellPosition& pos):NormalCard(pos)
{
	cardCode = "CEL";
}

void Card_CEL::SetDestination(const CellPosition& dest)
{
	if (dest.IsValidCell() && dest.GetCellNum() != position.GetCellNum())
		destination = dest;
}

void Card_CEL::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("new card_cel! click on the destination cell...");
	CellPosition dest = pInput->GetCellClicked();
	while (!dest.IsValidCell() || dest.GetCellNum() == position.GetCellNum()) {
		pOutput->PrintMessage("Invalid! click on a grid that is not the card's own cell...");
		dest = pInput->GetCellClicked();
	}
	SetDestination(dest);
	pOutput->ClearStatusBar();
}

void Card_CEL::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("you have reached a card: <" + cardCode + ",destination:" + to_string(destination.GetCellNum()) + ">. click to continue...");
	if (!destination.IsValidCell())
		return;
	pGrid->UpdatePlayerCell(pPlayer, destination);
}

Card_CEL::~Card_CEL()
{
}

void Card_CEL::Save(ofstream& OutFile)
{
	Card::Save(OutFile);
	OutFile << " " << destination.GetCellNum() << endl;
}

void Card_CEL::Load(ifstream& Infile)
{
	int num = 0;

	if (!(Infile >> num) ||
		num < 1 ||
		num > NumVerticalCells * NumHorizontalCells)
	{
		Infile.setstate(ios::failbit);
		return;
	}

	CellPosition dest(num);

	if (!dest.IsValidCell() ||
		dest.GetCellNum() == position.GetCellNum())
	{
		Infile.setstate(ios::failbit);
		return;
	}

	SetDestination(dest);
}
Card* Card_CEL::Clone() const
{
	return new Card_CEL(*this);
}
bool Card_CEL::IsValidPosition(
	const CellPosition& pos) const
{
	if (!Card::IsValidPosition(pos))
		return false;

	if (destination.IsValidCell() &&
		destination.GetCellNum() == pos.GetCellNum())
		return false;

	return true;
}