#include "Card.h"
int Card::nextID = 1;

Card::Card(const CellPosition& pos)
{
	position = pos;
	AssignNewID();
}
CellPosition Card::GetPosition() const
{
	return position;
}

void Card::SetCardCode(string ccode)
{
	///TOODO: Make any needed validations (if any)

	cardCode = ccode; 
}

string Card::GetCardCode()
{
	return cardCode;
}


void Card::Draw(Output* pOutput, bool highlighted) const
{
	pOutput->DrawCell(position, cardCode, highlighted);
}


void Card::ReadCardInputs(Grid * pGrid)
{
	// we should not make it pure virtual because some Cards doesn't have parameters
	// and if we make it pure virtual, that will make those Cards abstract classes
}

bool Card::IsValidPosition(const CellPosition & pos)const {
	return (pos.GetCellNum() != 1 && pos.GetCellNum() != 99);
}
void Card::Save(ofstream& OutFile)
{
	OutFile << cardID << " "
		<< cardCode << " "
		<< position.GetCellNum();
}
void Card::Load(ifstream& Infile)
{
}
Card::~Card()
{
}
void Card::SetPosition(const CellPosition& pos)
{
	position = pos;
}
int Card::GetCardID() const
{
	return cardID;
}

void Card::SetCardID(int id)
{
	if (id <= 0)
		return;

	cardID = id;

	if (id >= nextID)
		nextID = id + 1;
}

void Card::AssignNewID()
{
	cardID = nextID;
	nextID++;
}