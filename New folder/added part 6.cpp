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
//const int SIZE = 7;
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
//	string leftTitle = "  YOUR FLEET";
//	cout << leftTitle;
//	int len = leftTitle.length();
//	for (int i = len; i < 3 + 2 * SIZE + 8; i++) cout << " ";
//	cout << "ENEMY WATERS\n";
//	cout << "   ";
//	for (int c = 0; c < SIZE; c++) cout << c << " ";
//	cout << "        ";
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
//const int NUM_SHIPS = 4;
//const int shipSizes[NUM_SHIPS] = { 4, 3, 3, 2 };
//const string shipNames[NUM_SHIPS] = { "Battleship", "Cruiser", "Submarine", "Patrol Boat" };
//
//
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
//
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
//		shipGrid[r][c] = shipIndex;
//	}
//}
//
//
//bool parseCoordinate(string text, int& row, int& col) {
//	if (text.length() != 2) return false;
//	char letter = toupper(text[0]);
//	char digit = text[1];
//	if (letter < 'A' || letter > 'A' + SIZE - 1) return false;
//	if (digit < '0' || digit > '0' + SIZE - 1) return false;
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
//const int SHOT_REPEAT = 0;
//const int SHOT_MISS = 1;
//const int SHOT_HIT = 2;
//const int SHOT_SUNK = 3;
//
//
//void initShipGrid(int shipGrid[SIZE][SIZE]) {
//	for (int r = 0; r < SIZE; r++)
//		for (int c = 0; c < SIZE; c++)
//			shipGrid[r][c] = -1;
//}
//
//
//void initShipHealth(int shipHealth[NUM_SHIPS]) {
//	for (int i = 0; i < NUM_SHIPS; i++)
//		shipHealth[i] = shipSizes[i];
//}
//
//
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
//void waitForPlayer(string name) {
//	clearScreen();
//	cout << "Pass the device to " << name << ".\n";
//	cout << "Make sure the other player is not looking!\n";
//	pauseScreen();
//}
//
//
//void setupFleet(string name, char board[SIZE][SIZE], int grid[SIZE][SIZE]) {
//	clearScreen();
//	cout << name << ", place your ships.\n\n";
//	cout << "Place ships (M)anually or (R)andomly? ";
//	char mode;
//	cin >> mode;
//	cin.ignore(10000, '\n');
//
//	if (mode == 'M' || mode == 'm')
//		placeShipsManual(board, grid);
//	else
//		placeShipsRandom(board, grid);
//
//	clearScreen();
//	cout << name << "'s fleet:\n\n";
//	showSingleBoard(board);
//	cout << "Remember where your ships are!";
//	pauseScreen();
//}
//
//
//void displayShotBoards(char track1[SIZE][SIZE], char track2[SIZE][SIZE], string name1, string name2) {
//	string leftTitle = "  " + name1 + "'s shots";
//	cout << leftTitle;
//	int len = leftTitle.length();
//	for (int i = len; i < 3 + 2 * SIZE + 8; i++) cout << " ";
//	cout << name2 << "'s shots\n";
//
//	cout << "   ";
//	for (int c = 0; c < SIZE; c++) cout << c << " ";
//	cout << "        ";
//	for (int c = 0; c < SIZE; c++) cout << c << " ";
//	cout << "\n";
//
//	for (int r = 0; r < SIZE; r++) {
//		cout << " " << char('A' + r) << " ";
//		printRow(track1, r, true);
//		cout << "      " << char('A' + r) << " ";
//		printRow(track2, r, true);
//		cout << "\n";
//	}
//	cout << "\n";
//}
//bool playTurn(string name1, string name2,
//	char track1[SIZE][SIZE], char track2[SIZE][SIZE],
//	char enemyBoard[SIZE][SIZE], int enemyGrid[SIZE][SIZE],
//	int enemyHealth[NUM_SHIPS], int& shots, bool isPlayer1, bool& quit) {
//
//	string attackerName = isPlayer1 ? name1 : name2;
//	string message = "";
//	string coord;
//	bool turnOver = false;
//
//	while (!turnOver) {
//		clearScreen();
//		cout << attackerName << "'s turn\n\n";
//		displayShotBoards(track1, track2, name1, name2);
//		cout << message << "\n";
//		cout << "Enter target (like B4) or Q to quit: ";
//		cin >> coord;
//		cin.ignore(10000, '\n');
//
//
//		if (coord == "Q" || coord == "q") {
//			cout << "Quit to the main menu? The game will be lost. (Y/N): ";
//			char sure;
//			cin >> sure;
//			cin.ignore(10000, '\n');
//			if (sure == 'Y' || sure == 'y') {
//				quit = true;
//				return false;
//			}
//			message = "Game continues.";
//			continue;
//		}
//
//		int row, col;
//		if (!parseCoordinate(coord, row, col)) {
//			message = "Invalid coordinate!";
//			continue;
//		}
//
//		int sunkShip = -1;
//		int result;
//		if (isPlayer1)
//			result = fireShot(enemyBoard, track1, enemyGrid, enemyHealth, row, col, sunkShip);
//		else
//			result = fireShot(enemyBoard, track2, enemyGrid, enemyHealth, row, col, sunkShip);
//
//		if (result == SHOT_REPEAT) {
//			message = "You already fired there!";
//			continue;
//		}
//
//		shots++;
//
//		if (result == SHOT_MISS) {
//
//			clearScreen();
//			cout << attackerName << "'s turn\n\n";
//			displayShotBoards(track1, track2, name1, name2);
//			cout << "Miss! Turn over.\n";
//			pauseScreen();
//			turnOver = true;
//		}
//		else {
//
//			if (allShipsSunk(enemyHealth)) {
//				clearScreen();
//				cout << attackerName << "'s turn\n\n";
//				displayShotBoards(track1, track2, name1, name2);
//				cout << "You sank the " << shipNames[sunkShip] << "!\n";
//				pauseScreen();
//				return true;
//			}
//
//			if (result == SHOT_HIT)
//				message = "Hit! Fire again!";
//			else
//				message = "You sank the " + shipNames[sunkShip] + "! Fire again!";
//		}
//	}
//
//	return false;
//}
//
//
//void playPvP() {
//	string name1, name2;
//	clearScreen();
//	cout << "Player 1 name: ";
//	getline(cin, name1);
//	cout << "Player 2 name: ";
//	getline(cin, name2);
//	if (name1 == "") name1 = "Player 1";
//	if (name2 == "") name2 = "Player 2";
//
//
//	char board1[SIZE][SIZE];
//	char track1[SIZE][SIZE];
//	int grid1[SIZE][SIZE];
//	int health1[NUM_SHIPS];
//
//
//	char board2[SIZE][SIZE];
//	char track2[SIZE][SIZE];
//	int grid2[SIZE][SIZE];
//	int health2[NUM_SHIPS];
//
//	initBoard(board1);  initBoard(track1);  initShipGrid(grid1);  initShipHealth(health1);
//	initBoard(board2);  initBoard(track2);  initShipGrid(grid2);  initShipHealth(health2);
//
//	waitForPlayer(name1);
//	setupFleet(name1, board1, grid1);
//	waitForPlayer(name2);
//	setupFleet(name2, board2, grid2);
//
//	int shots1 = 0, shots2 = 0;
//	string winner = "";
//
//	bool quit = false;
//
//	while (winner == "") {
//		if (playTurn(name1, name2, track1, track2, board2, grid2, health2, shots1, true, quit)) {
//			winner = name1;
//			break;
//		}
//		if (quit) return;
//
//		if (playTurn(name1, name2, track1, track2, board1, grid1, health1, shots2, false, quit)) {
//			winner = name2;
//		}
//		if (quit) return;
//	}
//
//	clearScreen();
//	cout << "=================================\n";
//	cout << "   " << winner << " WINS!\n";
//	cout << "=================================\n\n";
//	cout << name1 << " fired " << shots1 << " shots.\n";
//	cout << name2 << " fired " << shots2 << " shots.\n";
//	pauseScreen();
//}
//
//bool isUnresolvedHit(char track[SIZE][SIZE], int grid[SIZE][SIZE], int health[NUM_SHIPS], int r, int c) {
//	return track[r][c] == HIT && health[grid[r][c]] > 0;
//}
//
//void computerEasy(char track[SIZE][SIZE], int& row, int& col) {
//	do {
//		row = rand() % SIZE;
//		col = rand() % SIZE;
//	} while (track[row][col] != WATER);
//}
//
//void computerMedium(char track[SIZE][SIZE], int grid[SIZE][SIZE], int health[NUM_SHIPS], int& row, int& col) {
//	int dr[4] = { -1, 1, 0, 0 };
//	int dc[4] = { 0, 0, -1, 1 };
//	for (int r = 0; r < SIZE; r++) {
//		for (int c = 0; c < SIZE; c++) {
//			if (isUnresolvedHit(track, grid, health, r, c)) {
//				for (int d = 0; d < 4; d++) {
//					int nr = r + dr[d];
//					int nc = c + dc[d];
//					if (nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE && track[nr][nc] == WATER) {
//						row = nr;
//						col = nc;
//						return;
//					}
//				}
//			}
//		}
//	}
//	computerEasy(track, row, col);
//}
//
//void computerHard(char track[SIZE][SIZE], int grid[SIZE][SIZE], int health[NUM_SHIPS], int& row, int& col) {
//	int score[SIZE][SIZE];
//	for (int r = 0; r < SIZE; r++)
//		for (int c = 0; c < SIZE; c++)
//			score[r][c] = 0;
//
//	for (int s = 0; s < NUM_SHIPS; s++) {
//		if (health[s] == 0) continue;
//		int size = shipSizes[s];
//		for (int r = 0; r < SIZE; r++) {
//			for (int c = 0; c < SIZE; c++) {
//				for (int d = 0; d < 2; d++) {
//					bool horizontal = (d == 0);
//					bool valid = true;
//					int hits = 0;
//					for (int i = 0; i < size; i++) {
//						int rr = horizontal ? r : r + i;
//						int cc = horizontal ? c + i : c;
//						if (rr >= SIZE || cc >= SIZE || track[rr][cc] == MISS) {
//							valid = false;
//							break;
//						}
//						if (track[rr][cc] == HIT) {
//							if (health[grid[rr][cc]] == 0) {
//								valid = false;
//								break;
//							}
//							hits++;
//						}
//					}
//					if (valid) {
//						for (int i = 0; i < size; i++) {
//							int rr = horizontal ? r : r + i;
//							int cc = horizontal ? c + i : c;
//							if (track[rr][cc] == WATER)
//								score[rr][cc] += 1 + hits * 10;
//						}
//					}
//				}
//			}
//		}
//	}
//
//	int best = -1;
//	int ties = 0;
//	for (int r = 0; r < SIZE; r++) {
//		for (int c = 0; c < SIZE; c++) {
//			if (track[r][c] == WATER) {
//				if (score[r][c] > best) {
//					best = score[r][c];
//					row = r;
//					col = c;
//					ties = 1;
//				}
//				else if (score[r][c] == best) {
//					ties++;
//					if (rand() % ties == 0) {
//						row = r;
//						col = c;
//					}
//				}
//			}
//		}
//	}
//}
//
//void computerChooseShot(int level, char track[SIZE][SIZE], int grid[SIZE][SIZE], int health[NUM_SHIPS], int& row, int& col) {
//	if (level == 1) computerEasy(track, row, col);
//	else if (level == 2) computerMedium(track, grid, health, row, col);
//	else computerHard(track, grid, health, row, col);
//}
//
//bool playerTurnVsComputer(string name, char myBoard[SIZE][SIZE], char myTrack[SIZE][SIZE],
//	char cBoard[SIZE][SIZE], int cGrid[SIZE][SIZE], int cHealth[NUM_SHIPS], int& shots, bool& quit) {
//
//	string message = "";
//	string coord;
//	bool turnOver = false;
//
//	while (!turnOver) {
//		clearScreen();
//		cout << name << "'s turn\n\n";
//		displayBoards(myBoard, myTrack);
//		cout << message << "\n";
//		cout << "Enter target (like B4) or Q to quit: ";
//		cin >> coord;
//		cin.ignore(10000, '\n');
//
//		if (coord == "Q" || coord == "q") {
//			cout << "Quit to the main menu? The game will be lost. (Y/N): ";
//			char sure;
//			cin >> sure;
//			cin.ignore(10000, '\n');
//			if (sure == 'Y' || sure == 'y') {
//				quit = true;
//				return false;
//			}
//			message = "Game continues.";
//			continue;
//		}
//
//		int row, col;
//		if (!parseCoordinate(coord, row, col)) {
//			message = "Invalid coordinate!";
//			continue;
//		}
//
//		int sunkShip = -1;
//		int result = fireShot(cBoard, myTrack, cGrid, cHealth, row, col, sunkShip);
//
//		if (result == SHOT_REPEAT) {
//			message = "You already fired there!";
//			continue;
//		}
//
//		shots++;
//
//		if (result == SHOT_MISS) {
//			clearScreen();
//			cout << name << "'s turn\n\n";
//			displayBoards(myBoard, myTrack);
//			cout << "Miss! Turn over.\n";
//			pauseScreen();
//			turnOver = true;
//		}
//		else {
//			if (allShipsSunk(cHealth)) {
//				clearScreen();
//				cout << name << "'s turn\n\n";
//				displayBoards(myBoard, myTrack);
//				cout << "You sank the " << shipNames[sunkShip] << "!\n";
//				pauseScreen();
//				return true;
//			}
//
//			if (result == SHOT_HIT)
//				message = "Hit! Fire again!";
//			else
//				message = "You sank the " + shipNames[sunkShip] + "! Fire again!";
//		}
//	}
//
//	return false;
//}
//
//bool computerTurn(int level, char myBoard[SIZE][SIZE], char myTrack[SIZE][SIZE],
//	char cTrack[SIZE][SIZE], int myGrid[SIZE][SIZE], int myHealth[NUM_SHIPS], int& shots) {
//
//	bool turnOver = false;
//
//	while (!turnOver) {
//		int row = 0, col = 0;
//		computerChooseShot(level, cTrack, myGrid, myHealth, row, col);
//
//		int sunkShip = -1;
//		int result = fireShot(myBoard, cTrack, myGrid, myHealth, row, col, sunkShip);
//		shots++;
//
//		clearScreen();
//		cout << "Computer's turn\n\n";
//		displayBoards(myBoard, myTrack);
//		cout << "Computer fires at " << char('A' + row) << col << "...\n";
//		if (result == SHOT_MISS)
//			cout << "Miss! Your turn.\n";
//		else if (result == SHOT_HIT)
//			cout << "It hit one of your ships!\n";
//		else
//			cout << "It sank your " << shipNames[sunkShip] << "!\n";
//		pauseScreen();
//
//		if (result == SHOT_MISS)
//			turnOver = true;
//		else if (allShipsSunk(myHealth))
//			return true;
//	}
//
//	return false;
//}
//
//void playPvC() {
//	string name;
//	clearScreen();
//	cout << "Your name: ";
//	getline(cin, name);
//	if (name == "") name = "Player";
//
//	int level = 0;
//	while (level < 1 || level > 3) {
//		clearScreen();
//		cout << "Choose difficulty:\n\n";
//		cout << "1. Easy\n";
//		cout << "2. Medium\n";
//		cout << "3. Hard\n\n";
//		cout << "Enter your choice: ";
//		level = getMenuChoice();
//	}
//
//	char myBoard[SIZE][SIZE];
//	char myTrack[SIZE][SIZE];
//	int myGrid[SIZE][SIZE];
//	int myHealth[NUM_SHIPS];
//
//	char cBoard[SIZE][SIZE];
//	char cTrack[SIZE][SIZE];
//	int cGrid[SIZE][SIZE];
//	int cHealth[NUM_SHIPS];
//
//	initBoard(myBoard);  initBoard(myTrack);  initShipGrid(myGrid);  initShipHealth(myHealth);
//	initBoard(cBoard);  initBoard(cTrack);  initShipGrid(cGrid);  initShipHealth(cHealth);
//
//	setupFleet(name, myBoard, myGrid);
//	placeShipsRandom(cBoard, cGrid);
//
//	int myShots = 0, compShots = 0;
//	string winner = "";
//	bool quit = false;
//
//	while (winner == "") {
//		if (playerTurnVsComputer(name, myBoard, myTrack, cBoard, cGrid, cHealth, myShots, quit)) {
//			winner = name;
//			break;
//		}
//		if (quit) return;
//
//		if (computerTurn(level, myBoard, myTrack, cTrack, myGrid, myHealth, compShots)) {
//			winner = "Computer";
//		}
//	}
//
//	clearScreen();
//	cout << "=================================\n";
//	cout << "   " << winner << " WINS!\n";
//	cout << "=================================\n\n";
//	cout << name << " fired " << myShots << " shots.\n";
//	cout << "Computer fired " << compShots << " shots.\n";
//	pauseScreen();
//}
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
//			playPvP();
//			break;
//		case 2:
//			cout << "\nNo one to play with huh!... dw, The computer will play with you then! ;)\n";
//			pauseScreen();
//			playPvC();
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