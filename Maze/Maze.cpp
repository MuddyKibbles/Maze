/*
	GPF Week 6 - Maze Start Code
*/

#include <iostream>
#include <vector>
#include <time.h>
#include <stdio.h>
#include <fstream>
#include "Framework.h"
#include <string>
using namespace std;

// Screen dimensions
int gScreenWidth{ 800 };
int gScreenHeight{ 600 };

// Delay to slow things down
int gTimeDelayMS{ 100 };

// Maze size as constants
constexpr int kMazeColumnsX{ 20 };
constexpr int kMazeRowsY{ 20 };

/*
	2 Dimensional Arrays
	You can think of these as being an array of arrays

	The maze has kMazeColumnsX columns across (20 by default) represented by an array
	We then have kMazeRowsY (20) of these arrays, one for each row

	Columns and rows can be confusing so we tend to prefer working with x and y
	x is the horizontal axis (columns) across and y is the vertical axis (rows) down.

	Each single item is called a cell.

	E.g. to output the value of the cell at 16 X (column 16) and 1 Y (row 1) we would write:
	cout << map[1][16] << endl; // outputs G
*/

char map[kMazeRowsY][kMazeColumnsX];
int mazeLVL = 1;


// Draw the maze to the screen
void DrawMaze() {
	for (int i = 0; i < kMazeRowsY; ++i)
	{
		for (int j = 0; j < kMazeColumnsX; ++j)
		{
			if (map[i][j] == 'W')
			{
				ChangeColour(0, 0, 0);
				DrawRectangle(j * 40, i * 30, 40, 30);
			}
			else if (map[i][j] == 'P')
			{
				ChangeColour(0, 0, 255);
				DrawRectangle(j * 40, i * 30, 40, 30);
			}
			else if (map[i][j] == 'G')
			{
				ChangeColour(255, 0, 0);
				DrawRectangle(j * 40, i * 30, 40, 30);
			}
			else if (map[i][j] == '.')
			{
				ChangeColour(255, 255, 255);
				DrawRectangle(j * 40, i * 30, 40, 30);
			}
			else if (map[i][j] == 'B')
			{
				ChangeColour(0, 255, 0);
				DrawRectangle(j * 40, i * 30, 40, 30);
			}


		}
	}
}

//Save the game
void SaveGame(int playerX, int playerY)
{
	ofstream file("SaveGame.txt");
	file << playerX << " " << playerY << endl;
	if (file.fail())
	{
		cout << "Error saving game." << endl;
	}
	else
	{
		cout << "Game saved successfully." << endl;
	}
}

//Load the game
void LoadGame(int &playerX, int &playerY)
{
	ifstream file("SaveGame.txt");
	file >> playerX >> playerY;
	if (file.fail())
	{
		cout << "Error loading game." << endl;
	}
	else
	{
		cout << "Game loaded successfully." << endl;
	}
	map[playerY][playerX] = 'P';

}

void SaveMaze()
{
	ofstream file("Maze1.txt");
	for (int i = 0; i < kMazeRowsY; ++i)
	{
		for (int j = 0; j < kMazeColumnsX; ++j)
		{
			file << map[i][j];
		}
		file << endl;
	}
	if (file.fail())
	{
		cout << "Error saving maze." << endl;
	}
	else
	{
		cout << "Maze saved successfully." << endl;
	} 
}

void LoadMaze()
{
	string mazeName = "Maze"+to_string(mazeLVL)+".txt";
	ifstream file(mazeName);
	for (int i = 0; i < kMazeRowsY; ++i)
	{
		for (int j = 0; j < kMazeColumnsX; ++j)
		{
			file >> map[i][j];
		}
	}
}



//Gets Player Position
void GetPlayerPos(int &playerX, int &playerY) {
	for (int i = 0; i < kMazeRowsY; ++i)
	{
		for (int j = 0; j < kMazeColumnsX; ++j)
		{
			if (map[i][j] == 'P')
			{
			playerX = j;
			playerY = i;
			return;
			}
		}
	}
}

//Randonise the Goo starting location. 'G' is taken so using 'B' for goo.
void RandomGooStart()
{
	int randGooX;
	int randGooY;

	do
	{
		randGooX = (rand() % 20);
		randGooY = (rand() % 20);
	} while (map[randGooY][randGooX] != '.');

	map[randGooY][randGooX] = 'B';

}

//Selecting a Game Mode

enum class GameMode
{
	Infinite,
	RaceAgainstGoo,
	TimeTrial,
};

GameMode currentGameMode;

void SelectGamemode()
{
	cout << "Select a Game Mode:" << endl;
	cout << "1. Endless" << endl;
	cout << "2. Race Against Goo" << endl;
	cout << "3. Time Trial" << endl;
	int choice;
	cin >> choice;
	switch (choice)
	{
	case 1:
		currentGameMode = GameMode::Infinite;
		LoadMaze();
		break;
	case 2:
		currentGameMode = GameMode::RaceAgainstGoo;
		RandomGooStart();
		break;
	case 3:
		currentGameMode = GameMode::TimeTrial;
		break;
	default:
		cout << "Invalid choice. Defaulting to Classic mode." << endl;
		currentGameMode = GameMode::Infinite;
	}
}

//Movement Boolean
bool CanMoveThere(int x, int y)
{

	if (map[y][x] != 'W')
	{
		return true;
	}
	return false;
}

//Goo Movement (When player moves goo spread in ALL available directions

void UpdateGoo()
{
	if (currentGameMode != GameMode::RaceAgainstGoo)
	{
		return;
	}


	for (int i = 0; i < kMazeRowsY; ++i)
	{
		for (int j = 0; j < kMazeColumnsX; ++j)
		{
			if (map[i][j] == 'B')
			{

				if (i > 0 and map[i - 1][j] == '.')
				{
					map[i - 1][j] = 'N';
				}
				if (j < kMazeColumnsX - 1 and map[i][j + 1] == '.')
				{
					map[i][j + 1] = 'N';
				}
				if (i < kMazeRowsY - 1 and map[i + 1][j] == '.')
				{
					map[i + 1][j] = 'N';
				}
				if (j > 0 and map[i][j - 1] == '.')
				{
					map[i][j - 1] = 'N';
				}
			}
		}
	}
	for (int i = 0; i < kMazeRowsY; ++i)
	{
		for (int j = 0; j < kMazeColumnsX; ++j)
		{
			if (map[i][j] == 'N')
			{
				map[i][j] = 'B';
			}
		}
	}
}

//Random Goal Location
void NewGoal()
{
	int randX;
	int randY;

	do
	{
		randX = (rand() % 20);
		randY = (rand() % 20);
	} while (map[randY][randX] != '.' or (map[randX][randY] == 'W'));

	map[randY][randX] = 'G';
}

//Movement
void MovePlayer()
{
	int playerX = 0;
	int playerY = 0;

	GetPlayerPos(playerX, playerY);

	int oldX = playerX;
	int oldY = playerY;

	switch (GetLastKeyPressed())
	{
	case EKeyPressed::eLeft:
		if (CanMoveThere(playerX - 1, playerY))
			playerX--;
		break;
	case EKeyPressed::eRight:
		if (CanMoveThere(playerX + 1, playerY))
			playerX++;
		break;
	case EKeyPressed::eDown:
		if (CanMoveThere(playerX, playerY + 1))
			playerY++;
		break;
	case EKeyPressed::eUp:
		if (CanMoveThere(playerX, playerY - 1))
			playerY--;
		break;
	case EKeyPressed::eSave:
		SaveGame(playerX, playerY);
		break;
	case EKeyPressed::eLoad:
		LoadGame(playerX, playerY);
		break;
	default:
		break;
	}

	if (playerX != oldX or playerY != oldY)
	{

		if (map[playerY][playerX] == 'G')
		{
			if (currentGameMode == GameMode::TimeTrial)
			{
				cout << "Goal Reached!" << endl;
				cout << "Score: " << GetElapsedTime() << endl;
				exit(1);
			}
			else
			{
				mazeLVL++;
				LoadMaze();
				NewGoal();
			}
		}

		map[oldY][oldX] = '.';
		map[playerY][playerX] = 'P';

		UpdateGoo();
	}



}

int main()
{
	srand(time(0));
	SelectGamemode();
	if (currentGameMode == GameMode::TimeTrial)
	{
		StartClock();
	}
	NewGoal();



	while (UpdateFramework())
	{
		MovePlayer();
		DrawMaze();
	}

	return 0;
}
