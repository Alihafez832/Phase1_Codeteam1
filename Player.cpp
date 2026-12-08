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

void Player::Move(Grid * pGrid, int diceNumber)
{

	

		// 1. Store the dice number
		justRolledDiceNum = diceNumber;

		// A dead player cannot move
		if (lives <= 0)
			return;

		// 2. Calculate the destination cell
		CellPosition position = pCell->GetCellPosition();

		int destinationCellNum = position.GetCellNum() + diceNumber;

		// If the player exceeds the last cell, discard the move
		if (destinationCellNum > NumVerticalCells * NumHorizontalCells)
			return;

		position.AddCellNum(diceNumber);

		// 3. Move the player to the destination cell
		pGrid->UpdatePlayerCell(this, position);

		// 4. Check for collision with another player
		Player* pOtherPlayer = pGrid->GetPlayerAtCell(position, this);

		if (pOtherPlayer != NULL)
			pOtherPlayer->Kill(pGrid);

		// 5. Apply the destination cell's card, if it has one
		Card* pCard = pCell->GetCard();

		if (pCard != NULL)
			pCard->Apply(pGrid, this);

		// 6. Check if the player reached the final cell
		if (lives > 0 &&
			pCell->GetCellPosition().GetCellNum() ==
			NumVerticalCells * NumHorizontalCells)
		{
			pGrid->SetEndGame(true);
		}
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