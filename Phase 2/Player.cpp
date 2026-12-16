#include "Player.h"

#include "NormalCard.h"
#include "ChessCard.h"

Player::Player(Cell * pCell, int playerNum) : pCell(pCell), playerNum(playerNum),
lives(3), health(100), justRolledDiceNum(0) , extraRoll(false) , skipNextRoll(false)

{
	this->pCell = pCell;

	// Make all the needed initialization or validations
}

// ====== Setters and Getters ======

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetLives(int lives)
{
	if (lives < 0)
		this->lives = 0;
	else if (lives > 3)
		this->lives = 3;
	else
		this->lives = lives;
}

int Player::GetLives() const
{
	return lives;
}

int Player::GetHealth() const
{
	return health;
}

void Player::AddExtraLife(int amount)
{
	if (lives <= 0)
		return;
	SetLives(lives + amount);
}

void Player::IncreaseHealth(int amount)
{
	if (lives <= 0 || amount <= 0)
		return;
	health += amount;
	if (health > 100)
		health = 100;
}

int Player::GetJustRolledDiceNum() const
{
	return justRolledDiceNum;
}

void Player::SetExtraRoll(bool value)
{
	extraRoll = value;
}

bool Player::HasExtraRoll() const
{
	return extraRoll;
}

void Player::SetSkipNextRoll(bool value)
{
	skipNextRoll = value;
}

bool Player::MustSkipNextRoll() const
{
	return skipNextRoll;
}

// ====== Drawing Functions ======

void Player::Draw(Output* pOutput) const
{
	color playerColor = UI.PlayerColors[playerNum];


	pOutput->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);

}

void Player::ClearDrawing(Output* pOutput) const
{
	

	color cellColor;
	Card* pCard = pCell->GetCard();
	if (pCard == NULL)
	{
		cellColor = UI.CellColor_NoCard;
	}
	else
	{
		cellColor = pCard->GetCellColor();
	}
	pOutput->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);




}

// ====== Game Functions ======

void Player::MoveToCell(Grid* pGrid, const CellPosition& destination)
{
	Player* pOtherPlayer = NULL;
	if (destination.GetCellNum() != 1)
		pOtherPlayer = pGrid->GetPlayerAtCell(destination, this);
	if (pOtherPlayer != NULL)
		pOtherPlayer->Kill(pGrid);
	pGrid->UpdatePlayerCell(this, destination);
	if (pOtherPlayer != NULL)
		pOtherPlayer->Draw(pGrid->GetOutput());	
}

void Player::Move(Grid* pGrid, int diceNumber)
{



	// 1. Store the dice number (used by some cards)
	justRolledDiceNum = diceNumber;

	// 2. A dead player cannot move
	if (lives <= 0)
		return;

	// 3. Get the current position and calculate the destination
	CellPosition position = pCell->GetCellPosition();

	int destinationCellNum = position.GetCellNum() + diceNumber;
	// 4. If the destination exceeds cell 99, discard the move
	if (destinationCellNum > NumVerticalCells * NumHorizontalCells)
		return;

	// 5. Reaching exactly cell 99 means the player wins
	if (destinationCellNum == NumVerticalCells * NumHorizontalCells)
	{
		pGrid->SetEndGame(true);
		pGrid->PrintErrorMessage("player " + to_string(playerNum) + " wins! Click to continue...");
	}

	

	// 6. Update the CellPosition using the dice number
	position.AddCellNum(diceNumber);

	// 7. Move to the destination (this also kills a player standing there)
	MoveToCell(pGrid, position);
	// 8. Apply the card in the destination cell, if one exists
	Card* pCard = pCell->GetCard();
	if (pCard != NULL)
		pCard->Apply(pGrid, this);
}





void Player::Kill(Grid* pGrid)
{
	{
		if (lives <= 0)
			return;

		lives--;
		health = 100;

		CellPosition startPosition(NumVerticalCells - 1, 0);

		pGrid->UpdatePlayerCell(this, startPosition);
	}
}



void Player::DecreaseHealth(Grid* pGrid, int amount)
{
	// A dead player cannot lose more health
	if (lives <= 0 || amount<=0)
		return;

	// Decrease the player's health
	health -= amount;

	// If health reaches zero or below, kill the player
	if (health <= 0)
		Kill(pGrid);
}
void Player::Reset(Grid* pGrid)
{
	lives = 3;
	health = 100;
	justRolledDiceNum = 0;
	extraRoll = false;
	skipNextRoll = false;
	CellPosition startPosition(NumVerticalCells - 1, 0);
	pGrid->UpdatePlayerCell(this, startPosition);
}

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(health) + ", ";
	playersInfo += to_string(lives) + ")";
}