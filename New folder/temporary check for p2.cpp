//#include<iostream>
//#include<cstdlib>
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
//
//
//int main()
//{
//	int choice;
//	do {
//		clearScreen();
//		showMenu();
//		choice = getMenuChoice();
//
//		switch (choice)
//		{
//		case 1: {
//			char board1[SIZE][SIZE];
//			char track1[SIZE][SIZE];
//			initBoard(board1);
//			initBoard(track1);
//
//			board1[0][0] = SHIP;     
//			board1[2][3] = HIT;      
//			track1[4][4] = MISS;     
//
//			clearScreen();
//			displayBoards(board1, track1);
//			pauseScreen();
//			break;
//		}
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