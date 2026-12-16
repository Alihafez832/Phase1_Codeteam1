#include "Card_DIC.h"

Card_DIC::Card_DIC(const CellPosition& pos):NormalCard(pos)
{
	cardCode = "DIC";
	extraRoll = true;
}

void Card_DIC::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("new card_DIC! type the action (extra or skip) then press ENTER...");
	string action = pInput->GetString(pOutput);
	while (action != "extra" && action != "skip") {
		pOutput->PrintMessage("Invalid! type exactly (extra) or (skip) then click ENTER...");
		action = pInput->GetString(pOutput);
	}
	extraRoll = (action == "extra");
	pOutput->ClearStatusBar();
}

void Card_DIC::Apply(Grid* pGrid, Player* pPlayer)
{
	string what = extraRoll ? "extra roll" : "skip next roll";
	pGrid->PrintErrorMessage("you have reached a card: <" + cardCode + ", " + what + ">.click to continue...");
	if (extraRoll)
		pPlayer->SetExtraRoll(true);
	else
		pPlayer->SetSkipNextRoll(true);
}

Card_DIC::~Card_DIC()
{
}

void Card_DIC::Save(ofstream& OutFile)
{
	Card::Save(OutFile);
	OutFile << " " << (extraRoll ? "extra" : "skip") << endl;
}

void Card_DIC::Load(ifstream& Infile)
{
	string action;

	if (!(Infile >> action) ||
		(action != "extra" &&
			action != "skip"))
	{
		Infile.setstate(ios::failbit);
		return;
	}

	extraRoll = (action == "extra");
}
Card* Card_DIC::Clone() const
{
	return new Card_DIC(*this);
}