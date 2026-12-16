#include "Grid.h"
#include"ChessCard.h"
#include "Cell.h"
#include "Card.h"
#include "Player.h"

Grid::Grid(Input * pInput, Output * pOutput) : pInput(pInput), pOutput(pOutput) // Initializing pInput, pOutput
{
	// Allocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) // to allocate cells from bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // to allocate cells from left to right
		{
			cellList[i][j] = new Cell(i, j);
		}
	}

	// Allocate thePlayer Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		playerList[i] = new Player(cellList[NumVerticalCells-1][0], i); // first cell
		playerList[i]->Draw(pOutput); // initially draw players in the first cell
	}

	// Initialize currPlayerNumber with 0 (first player)
	currPlayerNumber = 0; // start with the first player

	// Initialize clipboard with NULL
	clipboard = NULL;

	// Initialize endGame with false
	endGame = false;
}


// ========= Adding or Removing Cards to Cells =========


bool Grid::AddCardToCell(Card * pNewCard)  ///TODO: think if any validation is needed
{
	// Get the cell position of pNewCard
	CellPosition pos = pNewCard->GetPosition();

	if (pos.IsValidCell()) // Check if valid position
	{
		// Get the previous Card of the Cell
		Card * pPrevCard = cellList[pos.VCell()][pos.HCell()]->GetCard();
		if( pPrevCard)  // the cell already contains a card (if not null)
			return false; // do NOT add and return false

		// Set the card of the Cell with the new card
		cellList[pos.VCell()][pos.HCell()]->SetCard(pNewCard);
		return true; // indicating that addition is done
	}

	return false; // if not a valid position
}

void Grid::RemoveCardFromCell(const CellPosition & pos)
{
	if (!pos.IsValidCell())
		return;

	if (selectedCardPosition.IsValidCell() &&
		selectedCardPosition.GetCellNum() ==
		pos.GetCellNum())
	{
		ClearSelection();
	}

	cellList[pos.VCell()][pos.HCell()]->SetCard(NULL);
}
Card* Grid::GetCardInCell(const CellPosition& pos) const
{
	if (!pos.IsValidCell())
		return NULL;
	return cellList[pos.VCell()][pos.HCell()]->GetCard();
}
void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
	// Clear the player's circle from the old cell position
	player->ClearDrawing(pOutput);

	// Set the player's CELL with the new position
	Cell * newCell = cellList[newPosition.VCell()][newPosition.HCell()];
	player->SetCell(newCell);	

	// Draw the player's circle on the new cell position
	player->Draw(pOutput);
}

Card* Grid::GetNextCard(const CellPosition& pos) const
{
	for (int num = pos.GetCellNum() + 1;num <= NumHorizontalCells * NumVerticalCells;num++) {
		CellPosition p(num);
		Card* pCard = cellList[p.VCell()][p.HCell()]->GetCard();
		if (pCard != NULL)
			return pCard;
	}
	return NULL;
}

Card* Grid::GetPreviousCard(const CellPosition& pos) const
{
	for (int num = pos.GetCellNum() - 1;num >=1;num--) {
		CellPosition p(num);
		Card* pCard = cellList[p.VCell()][p.HCell()]->GetCard();
		if (pCard != NULL)
			return pCard;
	}
	return NULL;
}


// ========= Setters and Getters Functions =========


Input * Grid::GetInput() const
{
	return pInput;
}

Output * Grid::GetOutput() const
{
	return pOutput;
}

void Grid::SetClipboard(Card* pCard)
{
	if (clipboard == pCard)
		return;

	delete clipboard;

	clipboard = pCard;
}

Card * Grid::GetClipboard() const // to be used in paste
{
	return clipboard;
}

void Grid::SetEndGame(bool endGame)
{
	this->endGame = endGame;
}

bool Grid::GetEndGame() const
{
	return endGame;
}



void Grid::Reset()
{
	currPlayerNumber = 0;
	endGame = false;

	// Reset all four players
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		playerList[i]->Reset(this);
	}

	
	
}

void Grid::AdvanceCurrentPlayer()
{
	// Check the next players, skipping anyone who has no lives
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount;

		if (playerList[currPlayerNumber]->GetLives() > 0)
			return;
	}

	// No alive players were found: end the game
	SetEndGame(true);
	
}



// ========= Other Getters =========


Player* Grid::GetPlayerAtCell(const CellPosition& position, const Player* currentPlayer) const
{
	
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			Player* pPlayer = playerList[i];

			if (pPlayer != currentPlayer &&
				pPlayer->GetLives() > 0 &&
				pPlayer->GetCell()->GetCellPosition().GetCellNum()
				== position.GetCellNum())
			{
				return pPlayer;
			}
		}

		return nullptr;
}


Player * Grid::GetCurrentPlayer() const
{
	return playerList[currPlayerNumber];
}

void Grid::HighlightCardRange(ChessCard* pCard)
{
	for (int i = 0;i < NumVerticalCells;i++) {
		for (int j = 0;j < NumHorizontalCells;j++) {
			if (pCard->IsInRange(cellList[i][j]->GetCellPosition())) {
				cellList[i][j]->SetHighlighted(true);
				cellList[i][j]->Draw(pOutput);
			}
		}
	}
	for (int i = 0;i < MaxPlayerCount;i++)
		playerList[i]->Draw(pOutput);
}

void Grid::ClearHighlights()
{
	for (int i = 0;i < NumVerticalCells;i++) {
		for (int j = 0;j < NumHorizontalCells;j++) {
			cellList[i][j]->SetHighlighted(false);
			cellList[i][j]->Draw(pOutput);
		}
	}
	for (int i = 0;i < MaxPlayerCount;i++)
		playerList[i]->Draw(pOutput);
}

int Grid::GetPlayersInCardRange(ChessCard* pCard, Player* players[]) const
{
	int count = 0;
	for (int i = 0;i < MaxPlayerCount;i++) {
		if (pCard->IsPlayerAffected(playerList[i]))
			players[count++] = playerList[i];
	}
	return count;
}

// ========= User Interface Functions =========


void Grid::UpdateInterface() const
{
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		// 1- Draw cells with or without cards 
		for (int i = NumVerticalCells-1; i >= 0 ; i--) // bottom up
		{
			for (int j = 0; j < NumHorizontalCells; j++) // left to right
			{
				cellList[i][j]->Draw(pOutput);
			}
		}

		// 2- Draw players
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->Draw(pOutput);
		}
	}
	else // In PLAY Mode
	{
		// 1- Print Player's Info
		string playersInfo = "";
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->AppendPlayerInfo(playersInfo); // passed by reference
			if (i < MaxPlayerCount-1) // except the last player
				playersInfo += ", ";
		}
		playersInfo += " | Curr = " + to_string(currPlayerNumber);

		pOutput->PrintPlayersInfo(playersInfo);

		// Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
		//       so we do NOT need draw all players again in UpdateInterface() of the Play mode
		// In addition, cards do NOT change positions in Play Mode, so need to draw them here too
	}
}

void Grid::PrintErrorMessage(string msg)
{
	pOutput->PrintMessage(msg);
	int x, y;
	pInput->GetPointClicked(x, y);
	pOutput->ClearStatusBar();
}


Grid::~Grid()
{
	delete clipboard;
	clipboard = NULL;

	
	delete pInput;
	delete pOutput;

	// Deallocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) 
	{
		for (int j = 0; j < NumHorizontalCells; j++) 
		{
			delete cellList[i][j];
		}
	}

	// Deallocate the Player Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		delete playerList[i];
	}
}

void Grid::SetSelectedCard(const CellPosition& pos)
{
	if (!pos.IsValidCell())
		return;

	if (GetCardInCell(pos) == NULL)
		return;

	ClearSelection();

	selectedCardPosition = pos;

	cellList[pos.VCell()][pos.HCell()]
		->SetHighlighted(true);
}

Card* Grid::GetSelectedCard() const
{
	return GetCardInCell(selectedCardPosition);
}

CellPosition Grid::GetSelectedCardPosition() const
{
	return selectedCardPosition;
}

void Grid::ClearSelection()
{
	if (selectedCardPosition.IsValidCell())
	{
		cellList[selectedCardPosition.VCell()]
			[selectedCardPosition.HCell()]
			->SetHighlighted(false);
	}

	selectedCardPosition = CellPosition();
}

int Grid::CountCardsByCode(const string& code) const
{
	int count = 0;

	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			Card* pCard = cellList[i][j]->GetCard();

			if (pCard != NULL &&
				pCard->GetCardCode() == code)
			{
				count++;
			}
		}
	}

	return count;
}
int Grid::GetCardCount() const
{
	int count = 0;

	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			if (cellList[i][j]->GetCard() != NULL)
			{
				count++;
			}
		}
	}

	return count;
}
void Grid::SaveAll(ofstream& OutFile) const
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			Card* pCard = cellList[i][j]->GetCard();

			if (pCard != NULL)
			{
				pCard->Save(OutFile);
			}
		}
	}
}
void Grid::ClearAllCards()
{
	ClearSelection();

	SetClipboard(NULL);

	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			Card* pCard = cellList[i][j]->GetCard();

			if (pCard != NULL)
			{
				cellList[i][j]->SetCard(NULL);

				delete pCard;
			}

			cellList[i][j]->SetHighlighted(false);
		}
	}
}