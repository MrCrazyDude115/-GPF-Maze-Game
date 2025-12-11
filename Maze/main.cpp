/*
	GPF Week 6 - Maze Start Code
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <time.h>
#include <stdio.h>
#include <cstdlib>
#include <ctime>

#include "Framework.h"
using namespace std;

// Screen dimensions
int gScreenWidth{ 800 };
int gScreenHeight{ 600 };

// Delay to slow things down
int gTimeDelayMS{ 100 };

// Maze size as constants
constexpr int kMazeColumnsX{ 20 };
constexpr int kMazeRowsY{ 20 };

ofstream output;
ifstream input;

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

char map[kMazeRowsY][kMazeColumnsX] = {
	// 20 columns (x axis) by 20 rows (y axis)
	// X0   X1   X2   X3   X4   X5   X6   X7   X8   X9   X10  X11  X12  X13  X14  X15  X16  X17  X18  X19 
	{ 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W' },	//Y0
	{ 'W', '.', '.', '.', 'F', 'W', 'F', '.', '.', 'W', 'W', '.', '.', '.', '.', 'W', 'G', '.', '.', 'W' },	//Y1
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W', '.', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W' },	//Y2
	{ 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W', '.', 'W', 'W', '.', 'W', 'F', '.', '.', '.', 'W' },	//Y3
	{ 'W', '.', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', 'W' },	//Y4
	{ 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', '.', '.', '.', 'W', '.', 'W', '.', '.', '.', '.', 'W' },	//Y5
	{ 'W', '.', 'W', '.', 'W', 'W', 'W', '.', 'F', 'W', 'W', '.', 'W', '.', 'W', '.', 'W', '.', '.', 'W' },	//Y6
	{ 'W', '.', 'W', '.', 'W', 'F', 'W', 'W', 'W', 'W', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W' },	//Y7
	{ 'W', '.', '.', '.', '.', '.', '.', '.', '.', '.', 'W', '.', '.', '.', 'W', '.', '.', '.', '.', 'W' },	//Y8
	{ 'W', '.', 'W', 'F', 'W', '.', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', 'W', 'W', 'W', '.', 'W', 'W' },	//Y9
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W' },	//Y10
	{ 'W', '.', '.', '.', 'F', 'W', '.', '.', '.', 'W', 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W' },	//Y11
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', '.', '.', '.', 'W', '.', 'W', 'W', 'W', 'W', '.', 'W' },	//Y12
	{ 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W', 'W', '.', 'W', 'F', 'W', '.', '.', '.', '.', 'W' },	//Y13
	{ 'W', '.', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W' },	//Y14
	{ 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', '.', 'W', '.', 'W', '.', 'W', '.', '.', '.', 'W', 'W' },	//Y15
	{ 'W', '.', 'W', '.', 'W', 'W', 'W', '.', '.', 'W', 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W' },	//Y16
	{ 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W', 'F', '.', 'W', 'W', 'W', '.', 'W', 'W', '.', 'W' },	//Y17
	{ 'W', '.', '.', '.', '.', '.', '.', '.', '.', 'W', 'F', '.', '.', '.', '.', '.', '.', '.', '.', 'W' },	//Y18
	{ 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W' },	//Y19
};

int playerX;
int playerY;

bool mazeLoaded = false;

bool CanMoveThere(int y, int x)
{
	switch (map[y][x])
	{
	case 'W':
		return false;
	default:
		return true;
	}
}

bool IsFirePit(int y, int x)
{
	switch (map[y][x])
	{
	case 'F':
		return true;
	default:
		return false;
	}
}

void SaveMaze(string fileName)
{
	output.open(fileName);

	for (int celly = 0; celly < kMazeRowsY; celly++)
	{
		for (int cellx = 0; cellx < kMazeColumnsX; cellx++)
		{
			output << map[celly][cellx] << " ";
		}
		output << endl;
	}
}

void LoadMaze(string fileName, int mode)
{
	mode = mode;
	fileName = fileName;
	input.open(fileName);

	for (int celly = 0; celly < kMazeRowsY; celly++)
	{
		for (int cellx = 0; cellx < kMazeColumnsX; cellx++)
		{
			input >> map[celly][cellx];
		}
		output << endl;
	}

	input.close();

	switch (mode) {
	case 1: // Classic Mode
		for (int celly = 0; celly < kMazeRowsY; celly++)
		{
			for (int cellx = 0; cellx < kMazeColumnsX; cellx++)
			{
				if (IsFirePit(celly, cellx)) {
					map[celly][cellx] = '.';
				}
			}
		}
	case 2: // Hazard Mode
		break;
	}
	
	if (!input)
	{
		cerr << "Selected map file could not be opened, loading DEFAULT" << endl;
	}
	else
	{
		cout << "Load Successful" << endl;
		mazeLoaded = true;
	}
}

void DrawMaze()
{
	for (int celly = 0; celly < kMazeRowsY; celly++) // for every row
	{
		for (int cellx = 0; cellx < kMazeColumnsX; cellx++)
		{
			switch (map[celly][cellx])
			{
			case 'W':
				ChangeColour(0, 0, 0);
				break;
			case '.':
				ChangeColour(255, 255, 255);
				break;
			case 'P':
				ChangeColour(38, 0, 255);
				break;
			case 'G':
				ChangeColour(255, 251, 0);
				break;
			case 'F':
				ChangeColour(254, 153, 0);
				break;
			default:
				break;
			}
			DrawRectangle(cellx * 40, celly * 30, 40, 30);
		}
	}
}

void GetScore()
{
	float timeToWin = GetElapsedTime();

	cout << "You win!" << " It took you " << timeToWin << " seconds to beat the maze." << endl;
	StartClock();
}

void GetNewGoal()
{
	GetScore();
	cout << "New goal assigned! Go!" << endl;

	bool isValid = false;

	while (!isValid) {
		int winX = (rand() % kMazeColumnsX);
		int winY = (rand() % kMazeRowsY);

		if (map[winY][winX] == '.')
		{
			isValid = true;
			map[winY][winX] = 'G';
		}
	}
}

void SetPlayerSpawn()
{
	//cout << "Setting player spawn" << endl;

	bool isValid = false;

	while (!isValid) {
		int winX = (rand() % kMazeColumnsX);
		int winY = (rand() % kMazeRowsY);

		if (map[winY][winX] == '.')
		{
			isValid = true;
			map[winY][winX] = 'P';
		}
	}
}

void FindPlayer()
{
	for (int celly = 0; celly < kMazeRowsY; celly++) // for every row
	{
		for (int cellx = 0; cellx < kMazeColumnsX; cellx++)
		{
			switch (map[celly][cellx])
			{
			case 'P':
			{
				playerX = cellx;
				playerY = celly;

				//cout << cellx << endl << celly << endl;
			}
			break;
			default:
				break;
			}
		}
	}
}

int main()
{
	srand(time(0));
	bool isDead = false;
	bool isSelecting = true;
	string fileName;
	int mode = 1;

	while (isSelecting) {
		cout << "Enter the name of the Maze you'd like to load" << endl;
		cin >> fileName;
		cout << "Choose which mode you'd like to play:" << endl << "1. Classic Mode: No Hazards, get to the end of the maze." << endl << "2. Hazard Mode: Dangers lurk within the maze. Be careful!" << endl;
		cin >> mode;

		if (mode > 2) {
			cout << "Invalid mode. Please try again." << endl;
		}
		else
			isSelecting = false;
	}

	LoadMaze(fileName, mode);

	//SetPlayerSpawn();
	FindPlayer();
	StartClock();

	while (UpdateFramework())
	{
		switch (GetLastKeyPressed())
		{
		case EKeyPressed::eUp:
			if (CanMoveThere(playerY - 1, playerX))
			{
				map[playerY][playerX] = '.';
				playerY--;
				
				if (map[playerY][playerX] == 'G') {
					map[playerY][playerX] = 'P';
					GetNewGoal();
				}
				else if (IsFirePit(playerY, playerX)) {
					cout << "You stepped onto a firepit and burned to death!" << endl;
					isDead = true;
				}
				else {
					map[playerY][playerX] = 'P';
				}
			}
			break;
		case EKeyPressed::eDown:
			//cout << CanMoveThere(playerY + 1, playerX) << endl;
			if (CanMoveThere(playerY + 1, playerX))
			{
				map[playerY][playerX] = '.';
				playerY++;

				if (map[playerY][playerX] == 'G') {
					map[playerY][playerX] = 'P';
					GetNewGoal();
				}
				else if (IsFirePit(playerY, playerX)) {
					cout << "You stepped onto a firepit and burned to death!" << endl;
					isDead = true;
				}
				else {
					map[playerY][playerX] = 'P';
				}
			}
			break;
		case EKeyPressed::eLeft:
			//cout << CanMoveThere(playerY, playerX - 1) << endl;
			if (CanMoveThere(playerY, playerX - 1))
			{
				map[playerY][playerX] = '.';
				playerX--;

				if (map[playerY][playerX] == 'G') {
					map[playerY][playerX] = 'P';
					GetNewGoal();
				}
				else if (IsFirePit(playerY, playerX)) {
					cout << "You stepped onto a firepit and burned to death!" << endl;
					isDead = true;
				}
				else {
					map[playerY][playerX] = 'P';
				}
			}
			break;
		case EKeyPressed::eRight:
			//cout << CanMoveThere(playerY, playerX + 1) << endl;
			if (CanMoveThere(playerY, playerX + 1))
			{
				map[playerY][playerX] = '.';
				playerX++;

				if (map[playerY][playerX] == 'G') {
					map[playerY][playerX] = 'P';
					GetNewGoal();
				}
				else if (IsFirePit(playerY, playerX)) {
					cout << "You stepped onto a firepit and burned to death!" << endl;
					isDead = true;
				}
				else {
					map[playerY][playerX] = 'P';
				}
			}
		case EKeyPressed::eSave:
			SaveMaze("LastSave");
			break;
		case EKeyPressed::eLoad:
			LoadMaze("LastSave", mode);
			FindPlayer();
			break;
		}
		DrawMaze();

		if (isDead)
		{
			break;
		}
	}

	return 0;
}
