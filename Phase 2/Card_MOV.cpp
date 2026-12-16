#include "Card_MOV.h"

Card_MOV::Card_MOV(const CellPosition& pos):NormalCard(pos)
{
	forward = true;
	cardCode = "MOV";
}

void Card_MOV::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("new card_MOV! type the direction (forward or backward) then press ENTER...");
	string direction = pInput->GetString(pOutput);
	while (direction != "backward" && direction != "forward") {
		pOutput->PrintMessage("Invalid! type exactly (forward) or (backward) then click ENTER...");
		direction = pInput->GetString(pOutput);
	}
	forward = (direction == "forward");
	pOutput->ClearStatusBar();
}

void Card_MOV::Apply(Grid* pGrid, Player* pPlayer)
{
	string dir = forward ? "forward" : "backward";
	pGrid->PrintErrorMessage("you have reached a card: <" + cardCode + ", " + dir + ">.click to continue...");
	int dice = pPlayer->GetJustRolledDiceNum();
	int currentNum = pPlayer->GetCell()->GetCellPosition().GetCellNum();
	int NewNum;
	if (forward)
		NewNum = currentNum + dice;
	else
		NewNum = currentNum - dice;
	if (NewNum == NumHorizontalCells * NumVerticalCells ) {
		CellPosition winPos(NewNum);
		pPlayer->MoveToCell(pGrid, winPos);
		pGrid->SetEndGame(true);
		return;
	}
	if (NewNum<1 || NewNum>NumHorizontalCells * NumVerticalCells)
		return;
	CellPosition newPos(NewNum);
	pPlayer->MoveToCell(pGrid, newPos);
	if (forward) {
		Card* pDestCard = pGrid->GetCardInCell(newPos);
		if (pDestCard != NULL)
			pDestCard->Apply(pGrid, pPlayer);
	}
}

Card_MOV::~Card_MOV()
{
}

void Card_MOV::Save(ofstream& OutFile)
{
	Card::Save(OutFile);
	OutFile << " " << (forward ? "forward" : "backward") << endl;
}

void Card_MOV::Load(ifstream& Infile)
{
	string direction;

	if (!(Infile >> direction) ||
		(direction != "forward" &&
			direction != "backward"))
	{
		Infile.setstate(ios::failbit);
		return;
	}

	forward = (direction == "forward");
}
Card* Card_MOV::Clone() const
{
	return new Card_MOV(*this);
}