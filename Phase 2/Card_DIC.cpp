#include "Card_DIC.h"

Card_DIC::Card_DIC(CellPosition& pos):NormalCard(pos)
{
	cardCode = "DIC";
	extraRoll = true;
}

void Card_DIC::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("new card_DIC! type the action (Extra or Skip) then press ENTER...");
	string action = pInput->GetString(pOutput);
	while (action != "Extra" && action != "Skip") {
		pOutput->PrintMessage("Invalid! type exactly (Extra) or (Skip) then click ENTER...");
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
