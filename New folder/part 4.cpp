//#include<iostream>
//#include<cstdlib>
//#include <string>
//#include <ctime>
//using namespace std;
//void clearScreen()
//{
//	system("cls");
//}
//void pauseScreen()
//{
//	cout << "\nPress enter to continue.";
//	cin.get();
//}
//void showTitle()
//{
//	cout << "===================================\n";
//	cout << "     BATTLESHIP: NAVAL STRIKE!     \n";
//	cout << "===================================\n\n";
//
//}
//void showMenu()
//{
//	showTitle();
//	cout << "1. PvP! :)\n";
//	cout << "2. PvC! ^_^\n";
//	cout << "3. How to play! *_*\n";
//	cout << "4. Exit! :(\n\n";
//	cout << "Enter your choice! ;)";
//}
//void showInstructions()
//{
//	clearScreen();
//	showTitle();
//	cout << "HOW TO PLAY... \n\n";
//	cout << "1. Each player must hide their ship on their grid and the other player must not know of its location.. keep em hidden!\n";
//	cout << "2. Take turns while guessing the coordinates to attack the opponents ships! :0\n";
//	cout << "3. You sink all the enemy ships you win.. else you lose cuz your own shops are drowned first.. @_@\n";
//	pauseScreen();
//
//}
//int getMenuChoice()
//{
//	int choice;
//	cin >> choice;
//	if (cin.fail())
//	{
//		cin.clear();
//		cin.ignore(10000, '\n');
//		return -1;
//	}
//	cin.ignore(10000, '\n');
//	return choice;
//}
//
//const int SIZE = 10;
//const char WATER = '~';
//const char SHIP = 'S';
//const char HIT = 'X';
//const char MISS = 'O';
//
//void initBoard(char board[SIZE][SIZE]) {
//	for (int r = 0; r < SIZE; r++)
//		for (int c = 0; c < SIZE; c++)
//			board[r][c] = WATER;
//}
//
//
//void printRow(char board[SIZE][SIZE], int r, bool hideShips) {
//	for (int c = 0; c < SIZE; c++) {
//		char cell = board[r][c];
//		if (hideShips && cell == SHIP) cell = WATER;
//		cout << cell << " ";
//	}
//}
//
//void displayBoards(char myBoard[SIZE][SIZE], char trackBoard[SIZE][SIZE]) {
//	cout << "      YOUR FLEET                 ENEMY WATERS\n";
//	cout << "   ";
//	for (int c = 0; c < SIZE; c++) cout << c << " ";
//	cout << "         ";
//	for (int c = 0; c < SIZE; c++) cout << c << " ";
//	cout << "\n";
//
//	for (int r = 0; r < SIZE; r++) {
//		cout << " " << char('A' + r) << " ";
//		printRow(myBoard, r, false);
//		cout << "      " << char('A' + r) << " ";
//		printRow(trackBoard, r, true);
//		cout << "\n";
//	}
//	cout << "\n";
//}
//const int NUM_SHIPS = 5;
//const int shipSizes[NUM_SHIPS] = { 5, 4, 3, 3, 2 };
//const string shipNames[NUM_SHIPS] = { "Carrier", "Battleship", "Cruiser", "Submarine", "Destroyer" };
//
//// Shows just one board (used while placing ships)
//void showSingleBoard(char board[SIZE][SIZE]) {
//	cout << "   ";
//	for (int c = 0; c < SIZE; c++) cout << c << " ";
//	cout << "\n";
//	for (int r = 0; r < SIZE; r++) {
//		cout << " " << char('A' + r) << " ";
//		for (int c = 0; c < SIZE; c++) cout << board[r][c] << " ";
//		cout << "\n";
//	}
//	cout << "\n";
//}
//
//// Is the ship inside the board and not touching another ship?
//bool canPlace(char board[SIZE][SIZE], int row, int col, int size, bool horizontal) {
//	for (int i = 0; i < size; i++) {
//		int r = horizontal ? row : row + i;
//		int c = horizontal ? col + i : col;
//		if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) return false;
//		if (board[r][c] != WATER) return false;
//	}
//	return true;
//}
//
//void placeShip(char board[SIZE][SIZE], int shipGrid[SIZE][SIZE],
//	int row, int col, int size, bool horizontal, int shipIndex) {
//	for (int i = 0; i < size; i++) {
//		int r = horizontal ? row : row + i;
//		int c = horizontal ? col + i : col;
//		board[r][c] = SHIP;
//		shipGrid[r][c] = shipIndex;   // remembers which ship is in this cell
//	}
//}
//
//// Turns text like "B4" into row = 1, col = 4
//bool parseCoordinate(string text, int& row, int& col) {
//	if (text.length() != 2) return false;
//	char letter = toupper(text[0]);
//	char digit = text[1];
//	if (letter < 'A' || letter > 'J') return false;
//	if (digit < '0' || digit > '9') return false;
//	row = letter - 'A';
//	col = digit - '0';
//	return true;
//}
//
//void placeShipsRandom(char board[SIZE][SIZE], int shipGrid[SIZE][SIZE]) {
//	for (int s = 0; s < NUM_SHIPS; s++) {
//		bool placed = false;
//		while (!placed) {
//			int row = rand() % SIZE;
//			int col = rand() % SIZE;
//			bool horizontal = (rand() % 2 == 0);
//			if (canPlace(board, row, col, shipSizes[s], horizontal)) {
//				placeShip(board, shipGrid, row, col, shipSizes[s], horizontal, s);
//				placed = true;
//			}
//		}
//	}
//}
//
//void placeShipsManual(char board[SIZE][SIZE], int shipGrid[SIZE][SIZE]) {
//	for (int s = 0; s < NUM_SHIPS; s++) {
//		bool placed = false;
//		while (!placed) {
//			clearScreen();
//			cout << "PLACE YOUR SHIPS\n\n";
//			showSingleBoard(board);
//			cout << "Placing: " << shipNames[s] << " (size " << shipSizes[s] << ")\n";
//			cout << "Enter start cell (like B4) and direction (H or V), e.g. B4 H: ";
//
//			string coord;
//			char dir;
//			cin >> coord >> dir;
//			cin.ignore(10000, '\n');
//
//			int row, col;
//			dir = toupper(dir);
//			if (!parseCoordinate(coord, row, col) || (dir != 'H' && dir != 'V')) {
//				cout << "\nInvalid input!";
//				pauseScreen();
//				continue;
//			}
//
//			bool horizontal = (dir == 'H');
//			if (!canPlace(board, row, col, shipSizes[s], horizontal)) {
//				cout << "\nShip doesn't fit there or overlaps another ship!";
//				pauseScreen();
//				continue;
//			}
//
//			placeShip(board, shipGrid, row, col, shipSizes[s], horizontal, s);
//			placed = true;
//		}
//	}
//}
//const int SHOT_REPEAT = 0;   // already fired there
//const int SHOT_MISS = 1;
//const int SHOT_HIT = 2;
//const int SHOT_SUNK = 3;
//
//// Fills the "which ship is here" grid with -1 (no ship)
//void initShipGrid(int shipGrid[SIZE][SIZE]) {
//	for (int r = 0; r < SIZE; r++)
//		for (int c = 0; c < SIZE; c++)
//			shipGrid[r][c] = -1;
//}
//
//// Each ship starts with as many "lives" as its size
//void initShipHealth(int shipHealth[NUM_SHIPS]) {
//	for (int i = 0; i < NUM_SHIPS; i++)
//		shipHealth[i] = shipSizes[i];
//}
//
//// Fires one shot at targetBoard and updates both boards
//int fireShot(char targetBoard[SIZE][SIZE], char trackBoard[SIZE][SIZE],
//	int shipGrid[SIZE][SIZE], int shipHealth[NUM_SHIPS],
//	int row, int col, int& sunkShip) {
//
//	if (targetBoard[row][col] == HIT || targetBoard[row][col] == MISS)
//		return SHOT_REPEAT;
//
//	if (targetBoard[row][col] == SHIP) {
//		targetBoard[row][col] = HIT;
//		trackBoard[row][col] = HIT;
//
//		int id = shipGrid[row][col];
//		shipHealth[id]--;
//		if (shipHealth[id] == 0) {
//			sunkShip = id;
//			return SHOT_SUNK;
//		}
//		return SHOT_HIT;
//	}
//
//	targetBoard[row][col] = MISS;
//	trackBoard[row][col] = MISS;
//	return SHOT_MISS;
//}
//
//bool allShipsSunk(int shipHealth[NUM_SHIPS]) {
//	for (int i = 0; i < NUM_SHIPS; i++)
//		if (shipHealth[i] > 0) return false;
//	return true;
//}
//
//
//
//int main()
//{
//	int choice;
//	srand(time(0));   
//	do {
//		clearScreen();
//		showMenu();
//		choice = getMenuChoice();
//
//		switch (choice)
//		{
//		case 1:
//			cout << "\nYou have chosen the goated player vs player!!\n";
//			pauseScreen();
//			break;
//		case 2:
//			cout << "\nNo one to play with huh!... dw, The computer will play with you then! ;)\n";
//			pauseScreen();
//			break;
//		case 3:
//			showInstructions();
//			break;
//		case 4:
//			cout << "\n Ahh leaving too soon :(... Anyways, Thanks for playing!  Goodbye! ;)\n";
//			break;
//		default:
//			cout << "\nInvalid choice entered!! Enter again from 1 to 4.\n";
//			pauseScreen();
//		}
//
//	} while (choice != 4);
//	return 0;
//}