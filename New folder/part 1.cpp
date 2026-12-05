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
//	cout << "====================================\n\n";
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
//		default:
//			cout << "\nInvalid choice entered!! Enter again from 1 to 4.\n";
//			pauseScreen();
//		}
//
//	} while (choice != 4);
//	return 0;
//}