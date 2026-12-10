#include "Player.h"

#include "NormalCard.h"
#include "ChessCard.h"

Player::Player(Cell * pCell, int playerNum) : pCell(pCell), playerNum(playerNum),
lives(3), health(100), justRolledDiceNum(0)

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
	// Make any needed validations
	this->lives = lives;
}

int Player::GetLives() const
{
	return lives;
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

	// 4. If the destination exceeds cell 100, discard the move
	if (destinationCellNum > NumVerticalCells * NumHorizontalCells + 1)
		return;

	// 5. Reaching exactly cell 100 means the player wins
	// Cell 100 is not an actual grid cell, so do not update pCell.
	if (destinationCellNum == NumVerticalCells * NumHorizontalCells + 1)
	{
		pGrid->SetEndGame(true);
		return;
	}

	// 6. Update the CellPosition using the dice number
	position.AddCellNum(diceNumber);

	// 7. Move and redraw the player in the destination cell
	pGrid->UpdatePlayerCell(this, position);

	// 8. Check for collision with another player at the destination
	Player* pOtherPlayer = pGrid->GetPlayerAtCell(position, this);

	if (pOtherPlayer != NULL)
		pOtherPlayer->Kill(pGrid);

	// 9. Apply the card in the destination cell, if one exists
	Card* pCard = pCell->GetCard();

	if (pCard != NULL)
		pCard->Apply(pGrid, this);
}





void Player::Kill(Grid* pGrid)
{
	if (lives <= 0)
		return;

	lives--;
	health = 100;

	CellPosition startPosition(NumVerticalCells - 1, 0);

	pGrid->UpdatePlayerCell(this, startPosition);

}

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(health) + ", ";
	playersInfo += to_string(lives) + ")";
}