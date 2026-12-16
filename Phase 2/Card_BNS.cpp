#include "Card_BNS.h"

Card_BNS::Card_BNS(const CellPosition& pos):NormalCard(pos)
{
	cardCode = "BNS";
	giveLives = true;
	amount = 0;
}

void Card_BNS::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("new card_BNS! type the action (lives or health) then press ENTER...");
	string action = pInput->GetString(pOutput);
	while (action!= "lives" && action!="health"){
		pOutput->PrintMessage("Invalid! type exactly (lives) or (health) then click ENTER...");
		action = pInput->GetString(pOutput);
	}
	giveLives = (action == "lives");
	int maxAmount = giveLives ? 3 : 100;	
	pOutput->PrintMessage("enter the amount (0 to "+ to_string(maxAmount)+")...");
	int value = pInput->GetInteger(pOutput);
	while (value<0 || value>maxAmount) {
		pOutput->PrintMessage("Invalid! the amount must be between 0 and " + to_string(maxAmount) + "...");
		value = pInput->GetInteger(pOutput);
	}
	amount = value;
	pOutput->ClearStatusBar();
}

void Card_BNS::Apply(Grid* pGrid, Player* pPlayer)
{
	string what = giveLives ? "lives" : "health";
	pGrid->PrintErrorMessage("you have reached a card: <" + cardCode + ", " + what + ",amount =" + to_string(amount) + ">.click to continue...");
	if (giveLives)
		pPlayer->AddExtraLife(amount);
	else
		pPlayer->IncreaseHealth(amount);
}

Card_BNS::~Card_BNS()
{
}

void Card_BNS::Save(ofstream& OutFile)
{
	Card::Save(OutFile);
	OutFile << " " << (giveLives ? "lives":"health") << " " << amount << endl;
}

void Card_BNS::Load(ifstream& Infile)
{
	string action;
	int value = 0;
	if (!(Infile >> action >> value) || action != "lives" && action != "health") {
		Infile.setstate(ios::failbit);
		return;
	}
	int maxAmount = (action == "lives") ? 3 : 100;
	if (value<0 || value>maxAmount) {
		Infile.setstate(ios::failbit);
		return;
	}
	giveLives = (action == "lives");
	amount = value;
}
Card* Card_BNS::Clone() const
{
	return new Card_BNS(*this);
}