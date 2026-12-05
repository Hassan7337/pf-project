#include <raylib.h>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int SIZE = 7;
const char WATER = '~';
const char SHIP = 'S';
const char HIT = 'X';
const char MISS = 'O';

const int NUM_SHIPS = 4;
const int shipSizes[NUM_SHIPS] = { 4, 3, 3, 2 };
const string shipNames[NUM_SHIPS] = { "Battleship", "Cruiser", "Submarine", "Patrol Boat" };
const string levelNames[4] = { "", "Easy", "Medium", "Hard" };

const int SHOT_REPEAT = 0;
const int SHOT_MISS = 1;
const int SHOT_HIT = 2;
const int SHOT_SUNK = 3;

const int WIN_W = 1000;
const int WIN_H = 720;
const int CELL = 60;
const int BOARD_PX = SIZE * CELL;
const int LEFT_X = 60;
const int RIGHT_X = 520;
const int BOARD_Y = 170;

const Color WATER_COLOR = { 110, 180, 235, 255 };
const Color SHIP_COLOR = { 90, 100, 115, 255 };
const Color BG_COLOR = { 232, 243, 252, 255 };



const int MAX_SCORES = 10;
string scoreNames[MAX_SCORES];
int scoreShots[MAX_SCORES];
int scoreLevels[MAX_SCORES];
int scoreCount = 0;

void loadScores() {
	scoreCount = 0;
	ifstream file("highscores.txt");
	if (!file) return;
	string n;
	int s, l;
	while (scoreCount < MAX_SCORES && file >> n >> s >> l) {
		if (l < 1 || l > 3) l = 1;
		scoreNames[scoreCount] = n;
		scoreShots[scoreCount] = s;
		scoreLevels[scoreCount] = l;
		scoreCount++;
	}
	file.close();
}

void saveScores() {
	ofstream file("highscores.txt");
	for (int i = 0; i < scoreCount; i++)
		file << scoreNames[i] << " " << scoreShots[i] << " " << scoreLevels[i] << "\n";
	file.close();
}

// puts a new score in the right place (fewest shots first). Returns its rank, or 0 if it didn't make the top 10
int addScore(string name, int shotsTaken, int lvl) {
	int pos = scoreCount;
	for (int i = 0; i < scoreCount; i++) {
		if (shotsTaken < scoreShots[i] || (shotsTaken == scoreShots[i] && lvl > scoreLevels[i])) {
			pos = i;
			break;
		}
	}
	if (pos >= MAX_SCORES) return 0;

	int last = (scoreCount < MAX_SCORES) ? scoreCount : MAX_SCORES - 1;
	for (int i = last; i > pos; i--) {
		scoreNames[i] = scoreNames[i - 1];
		scoreShots[i] = scoreShots[i - 1];
		scoreLevels[i] = scoreLevels[i - 1];
	}
	scoreNames[pos] = name;
	scoreShots[pos] = shotsTaken;
	scoreLevels[pos] = lvl;
	if (scoreCount < MAX_SCORES) scoreCount++;

	saveScores();
	return pos + 1;
}


// =====================================================================
//  GAME LOGIC - the same functions as the console version
// =====================================================================
void initBoard(char board[SIZE][SIZE]) {
	for (int r = 0; r < SIZE; r++)
		for (int c = 0; c < SIZE; c++)
			board[r][c] = WATER;
}

void initShipGrid(int shipGrid[SIZE][SIZE]) {
	for (int r = 0; r < SIZE; r++)
		for (int c = 0; c < SIZE; c++)
			shipGrid[r][c] = -1;
}

void initShipHealth(int shipHealth[NUM_SHIPS]) {
	for (int i = 0; i < NUM_SHIPS; i++)
		shipHealth[i] = shipSizes[i];
}

bool canPlace(char board[SIZE][SIZE], int row, int col, int size, bool horizontal) {
	for (int i = 0; i < size; i++) {
		int r = horizontal ? row : row + i;
		int c = horizontal ? col + i : col;
		if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) return false;
		if (board[r][c] != WATER) return false;
	}
	return true;
}

void placeShip(char board[SIZE][SIZE], int shipGrid[SIZE][SIZE],
	int row, int col, int size, bool horizontal, int shipIndex) {
	for (int i = 0; i < size; i++) {
		int r = horizontal ? row : row + i;
		int c = horizontal ? col + i : col;
		board[r][c] = SHIP;
		shipGrid[r][c] = shipIndex;
	}
}

void placeShipsRandom(char board[SIZE][SIZE], int shipGrid[SIZE][SIZE]) {
	for (int s = 0; s < NUM_SHIPS; s++) {
		bool placed = false;
		while (!placed) {
			int row = rand() % SIZE;
			int col = rand() % SIZE;
			bool horizontal = (rand() % 2 == 0);
			if (canPlace(board, row, col, shipSizes[s], horizontal)) {
				placeShip(board, shipGrid, row, col, shipSizes[s], horizontal, s);
				placed = true;
			}
		}
	}
}

int fireShot(char targetBoard[SIZE][SIZE], char trackBoard[SIZE][SIZE],
	int shipGrid[SIZE][SIZE], int shipHealth[NUM_SHIPS],
	int row, int col, int& sunkShip) {

	if (targetBoard[row][col] == HIT || targetBoard[row][col] == MISS)
		return SHOT_REPEAT;

	if (targetBoard[row][col] == SHIP) {
		targetBoard[row][col] = HIT;
		trackBoard[row][col] = HIT;

		int id = shipGrid[row][col];
		shipHealth[id]--;
		if (shipHealth[id] == 0) {
			sunkShip = id;
			return SHOT_SUNK;
		}
		return SHOT_HIT;
	}

	targetBoard[row][col] = MISS;
	trackBoard[row][col] = MISS;
	return SHOT_MISS;
}

bool allShipsSunk(int shipHealth[NUM_SHIPS]) {
	for (int i = 0; i < NUM_SHIPS; i++)
		if (shipHealth[i] > 0) return false;
	return true;
}

bool isUnresolvedHit(char track[SIZE][SIZE], int grid[SIZE][SIZE], int health[NUM_SHIPS], int r, int c) {
	return track[r][c] == HIT && health[grid[r][c]] > 0;
}

void computerEasy(char track[SIZE][SIZE], int& row, int& col) {
	do {
		row = rand() % SIZE;
		col = rand() % SIZE;
	} while (track[row][col] != WATER);
}

void computerMedium(char track[SIZE][SIZE], int grid[SIZE][SIZE], int health[NUM_SHIPS], int& row, int& col) {
	int dr[4] = { -1, 1, 0, 0 };
	int dc[4] = { 0, 0, -1, 1 };
	for (int r = 0; r < SIZE; r++) {
		for (int c = 0; c < SIZE; c++) {
			if (isUnresolvedHit(track, grid, health, r, c)) {
				for (int d = 0; d < 4; d++) {
					int nr = r + dr[d];
					int nc = c + dc[d];
					if (nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE && track[nr][nc] == WATER) {
						row = nr;
						col = nc;
						return;
					}
				}
			}
		}
	}
	computerEasy(track, row, col);
}

void computerHard(char track[SIZE][SIZE], int grid[SIZE][SIZE], int health[NUM_SHIPS], int& row, int& col) {
	int score[SIZE][SIZE];
	for (int r = 0; r < SIZE; r++)
		for (int c = 0; c < SIZE; c++)
			score[r][c] = 0;

	for (int s = 0; s < NUM_SHIPS; s++) {
		if (health[s] == 0) continue;
		int size = shipSizes[s];
		for (int r = 0; r < SIZE; r++) {
			for (int c = 0; c < SIZE; c++) {
				for (int d = 0; d < 2; d++) {
					bool horizontal = (d == 0);
					bool valid = true;
					int hits = 0;
					for (int i = 0; i < size; i++) {
						int rr = horizontal ? r : r + i;
						int cc = horizontal ? c + i : c;
						if (rr >= SIZE || cc >= SIZE || track[rr][cc] == MISS) {
							valid = false;
							break;
						}
						if (track[rr][cc] == HIT) {
							if (health[grid[rr][cc]] == 0) {
								valid = false;
								break;
							}
							hits++;
						}
					}
					if (valid) {
						for (int i = 0; i < size; i++) {
							int rr = horizontal ? r : r + i;
							int cc = horizontal ? c + i : c;
							if (track[rr][cc] == WATER)
								score[rr][cc] += 1 + hits * 10;
						}
					}
				}
			}
		}
	}

	int best = -1;
	int ties = 0;
	for (int r = 0; r < SIZE; r++) {
		for (int c = 0; c < SIZE; c++) {
			if (track[r][c] == WATER) {
				if (score[r][c] > best) {
					best = score[r][c];
					row = r;
					col = c;
					ties = 1;
				}
				else if (score[r][c] == best) {
					ties++;
					if (rand() % ties == 0) {
						row = r;
						col = c;
					}
				}
			}
		}
	}
}

void computerChooseShot(int level, char track[SIZE][SIZE], int grid[SIZE][SIZE], int health[NUM_SHIPS], int& row, int& col) {
	if (level == 1) computerEasy(track, row, col);
	else if (level == 2) computerMedium(track, grid, health, row, col);
	else computerHard(track, grid, health, row, col);
}



void checkWindow() {
	if (WindowShouldClose()) {
		CloseWindow();
		exit(0);
	}
}

void drawCentered(const char* text, int y, int size, Color color) {
	DrawText(text, (WIN_W - MeasureText(text, size)) / 2, y, size, color);
}

// draws a button, returns true on the frame it is clicked
bool drawButton(int x, int y, int w, int h, const char* text) {
	Rectangle rec = { (float)x, (float)y, (float)w, (float)h };
	bool hover = CheckCollisionPointRec(GetMousePosition(), rec);
	Color fill = hover ? BLUE : DARKBLUE;
	DrawRectangleRec(rec, fill);
	DrawRectangleLines(x, y, w, h, BLACK);
	int tw = MeasureText(text, 24);
	DrawText(text, x + (w - tw) / 2, y + (h - 24) / 2, 24, WHITE);
	return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// which cell of the board at (x0, y0) is under the mouse? returns false if none
bool cellAt(int x0, int y0, int& row, int& col) {
	Vector2 m = GetMousePosition();
	if (m.x < x0 || m.y < y0) return false;
	col = (int)(m.x - x0) / CELL;
	row = (int)(m.y - y0) / CELL;
	return row < SIZE && col < SIZE;
}

// draws one board with its row letters and column numbers (like showSingleBoard)
void drawBoard(int x0, int y0, char board[SIZE][SIZE]) {
	for (int c = 0; c < SIZE; c++) {
		string num = to_string(c);
		DrawText(num.c_str(), x0 + c * CELL + CELL / 2 - 6, y0 - 26, 22, DARKGRAY);
	}
	for (int r = 0; r < SIZE; r++) {
		char letter[2] = { (char)('A' + r), '\0' };
		DrawText(letter, x0 - 28, y0 + r * CELL + CELL / 2 - 11, 22, DARKGRAY);
	}
	for (int r = 0; r < SIZE; r++) {
		for (int c = 0; c < SIZE; c++) {
			int x = x0 + c * CELL;
			int y = y0 + r * CELL;
			Color color = WATER_COLOR;
			if (board[r][c] == SHIP) color = SHIP_COLOR;
			else if (board[r][c] == HIT) color = RED;
			DrawRectangle(x, y, CELL, CELL, color);
			DrawRectangleLines(x, y, CELL, CELL, DARKBLUE);
			if (board[r][c] == HIT)
				DrawText("X", x + CELL / 2 - 9, y + CELL / 2 - 16, 32, WHITE);
			if (board[r][c] == MISS)
				DrawCircle(x + CELL / 2, y + CELL / 2, 9, WHITE);
		}
	}
}

void drawShotBoards(char track1[SIZE][SIZE], char track2[SIZE][SIZE], string name1, string name2, int active) {
	string title1 = name1 + "'s shots";
	string title2 = name2 + "'s shots";
	DrawText(title1.c_str(), LEFT_X, 100, 26, DARKGRAY);
	DrawText(title2.c_str(), RIGHT_X, 100, 26, DARKGRAY);
	drawBoard(LEFT_X, BOARD_Y, track1);
	drawBoard(RIGHT_X, BOARD_Y, track2);

	int x = (active == 0) ? LEFT_X : RIGHT_X;
	Rectangle frame = { (float)(x - 4), (float)(BOARD_Y - 4), (float)(BOARD_PX + 8), (float)(BOARD_PX + 8) };
	DrawRectangleLinesEx(frame, 4, GOLD);
}

void drawFleetBoards(char myBoard[SIZE][SIZE], char myTrack[SIZE][SIZE], bool frameEnemy) {
	DrawText("YOUR FLEET", LEFT_X, 100, 26, DARKGRAY);
	DrawText("ENEMY WATERS", RIGHT_X, 100, 26, DARKGRAY);
	drawBoard(LEFT_X, BOARD_Y, myBoard);
	drawBoard(RIGHT_X, BOARD_Y, myTrack);

	if (frameEnemy) {
		Rectangle frame = { (float)(RIGHT_X - 4), (float)(BOARD_Y - 4), (float)(BOARD_PX + 8), (float)(BOARD_PX + 8) };
		DrawRectangleLinesEx(frame, 4, GOLD);
	}
}

// ---------- screens that wait for the player ----------
int getMenuChoice() {
	int choice = 0;
	while (choice == 0) {
		checkWindow();
		BeginDrawing();
		ClearBackground(BG_COLOR);
		drawCentered("BATTLESHIP: NAVAL STRIKE!", 80, 52, DARKBLUE);
		drawCentered("sink the enemy fleet before yours goes down", 150, 24, DARKGRAY);
		int bx = (WIN_W - 340) / 2;
		if (drawButton(bx, 220, 340, 60, "Player vs Player")) choice = 1;
		if (drawButton(bx, 300, 340, 60, "Player vs Computer")) choice = 2;
		if (drawButton(bx, 380, 340, 60, "How to Play")) choice = 3;
		if (drawButton(bx, 460, 340, 60, "High Scores")) choice = 4;
		if (drawButton(bx, 540, 340, 60, "Exit")) choice = 5;
		EndDrawing();
	}
	return choice;
}

void showInstructions() {
	bool done = false;
	while (!done) {
		checkWindow();
		BeginDrawing();
		ClearBackground(BG_COLOR);
		drawCentered("HOW TO PLAY", 40, 48, DARKBLUE);
		DrawText("1. Each player hides 4 ships on a 7x7 grid: sizes 4, 3, 3 and 2.", 100, 140, 24, DARKGRAY);
		DrawText("2. Placing: left click puts a ship down, right click or R rotates it.", 100, 190, 24, DARKGRAY);
		DrawText("3. Take turns clicking a cell to fire. Red X = hit, white dot = miss.", 100, 240, 24, DARKGRAY);
		DrawText("4. Hit a ship and you get to shoot again!", 100, 290, 24, DARKGRAY);
		DrawText("5. Sink every enemy ship and you win.", 100, 340, 24, DARKGRAY);
		DrawText("6. In Player vs Player, pass the device when asked so nobody sees your fleet.", 100, 390, 24, DARKGRAY);
		DrawText("7. Beat the computer in as few shots as you can to reach the high scores.", 100, 440, 24, DARKGRAY);
		if (drawButton(400, 600, 200, 55, "Back")) done = true;
		EndDrawing();
	}
}

void showHighScores() {
	bool done = false;
	while (!done) {
		checkWindow();
		BeginDrawing();
		ClearBackground(BG_COLOR);
		drawCentered("HIGH SCORES", 30, 50, DARKBLUE);
		drawCentered("fewest shots to beat the computer", 90, 22, DARKGRAY);

		DrawText("Rank", 260, 150, 24, DARKBLUE);
		DrawText("Name", 360, 150, 24, DARKBLUE);
		DrawText("Shots", 580, 150, 24, DARKBLUE);
		DrawText("Level", 700, 150, 24, DARKBLUE);
		DrawRectangle(250, 185, 500, 3, DARKBLUE);

		if (scoreCount == 0)
			drawCentered("No scores yet - go beat the computer!", 300, 28, DARKGRAY);

		for (int i = 0; i < scoreCount; i++) {
			int y = 200 + i * 38;
			string rankText = to_string(i + 1);
			string shotsText = to_string(scoreShots[i]);
			DrawText(rankText.c_str(), 270, y, 24, BLACK);
			DrawText(scoreNames[i].c_str(), 360, y, 24, BLACK);
			DrawText(shotsText.c_str(), 580, y, 24, BLACK);
			DrawText(levelNames[scoreLevels[i]].c_str(), 700, y, 24, BLACK);
		}

		if (drawButton(400, 620, 200, 55, "Back")) done = true;
		EndDrawing();
	}
}

string getName(string prompt, string defaultName) {
	string name = "";
	int frames = 0;
	bool done = false;
	while (!done) {
		checkWindow();
		frames++;

		int key = GetCharPressed();
		while (key > 0) {
			if (name.length() < 10) {
				if (key == ' ') key = '_';
				if ((key >= '0' && key <= '9') || (key >= 'A' && key <= 'Z') || (key >= 'a' && key <= 'z') || key == '_')
					name += (char)key;
			}
			key = GetCharPressed();
		}
		if (IsKeyPressed(KEY_BACKSPACE) && name.length() > 0)
			name.pop_back();

		BeginDrawing();
		ClearBackground(BG_COLOR);
		drawCentered(prompt.c_str(), 150, 40, DARKBLUE);
		DrawRectangle(350, 250, 300, 60, WHITE);
		DrawRectangleLines(350, 250, 300, 60, DARKBLUE);
		string shown = name;
		if ((frames / 30) % 2 == 0) shown += "|";
		DrawText(shown.c_str(), 365, 265, 30, BLACK);
		drawCentered("letters, numbers and _ only (max 10 characters)", 335, 20, DARKGRAY);
		if (IsKeyPressed(KEY_ENTER)) done = true;
		if (drawButton(400, 400, 200, 55, "Continue")) done = true;
		EndDrawing();
	}
	if (name == "") name = defaultName;
	return name;
}

int getLevel() {
	int level = 0;
	while (level == 0) {
		checkWindow();
		BeginDrawing();
		ClearBackground(BG_COLOR);
		drawCentered("Choose difficulty", 110, 48, DARKBLUE);
		if (drawButton(300, 220, 300, 70, "Easy")) level = 1;
		if (drawButton(300, 310, 300, 70, "Medium")) level = 2;
		if (drawButton(300, 400, 300, 70, "Hard")) level = 3;
		DrawText("fires at random cells", 630, 242, 22, DARKGRAY);
		DrawText("hunts around its hits", 630, 332, 22, DARKGRAY);
		DrawText("calculates the best cell", 630, 422, 22, DARKGRAY);
		EndDrawing();
	}
	return level;
}

// screen that hides the board while the device is handed over
void waitForPlayer(string name) {
	bool done = false;
	while (!done) {
		checkWindow();
		BeginDrawing();
		ClearBackground(BG_COLOR);
		string text = "Pass the device to " + name;
		drawCentered(text.c_str(), 250, 44, DARKBLUE);
		drawCentered("Make sure the other player is not looking!", 320, 26, DARKGRAY);
		if (drawButton(390, 400, 220, 60, "I'm ready")) done = true;
		EndDrawing();
	}
}

bool askQuit() {
	int answer = 0;
	while (answer == 0) {
		checkWindow();
		BeginDrawing();
		ClearBackground(BG_COLOR);
		drawCentered("Quit to the main menu?", 230, 44, DARKBLUE);
		drawCentered("The game will be lost.", 295, 26, DARKGRAY);
		if (drawButton(290, 380, 190, 55, "Yes, quit")) answer = 1;
		if (drawButton(520, 380, 190, 55, "No, continue")) answer = 2;
		EndDrawing();
	}
	return answer == 1;
}


int getShipPlacement(string name, char board[SIZE][SIZE], int s, int& row, int& col, bool& horizontal) {
	int x0 = (WIN_W - BOARD_PX) / 2;
	int action = 0;
	while (action == 0) {
		checkWindow();
		if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) || IsKeyPressed(KEY_R))
			horizontal = !horizontal;

		BeginDrawing();
		ClearBackground(BG_COLOR);
		string title = name + ", place your fleet";
		drawCentered(title.c_str(), 20, 38, DARKBLUE);
		string info = "Placing: " + shipNames[s] + " (size " + to_string(shipSizes[s]) + ")";
		drawCentered(info.c_str(), 75, 28, DARKGRAY);
		string dirText = horizontal ? "Direction: horizontal (to the right)" : "Direction: vertical (downwards)";
		drawCentered(dirText.c_str(), 108, 22, DARKGRAY);
		drawBoard(x0, BOARD_Y, board);

		int r, c;
		if (cellAt(x0, BOARD_Y, r, c)) {
			bool ok = canPlace(board, r, c, shipSizes[s], horizontal);
			Color preview = ok ? Color{ 0, 200, 0, 140 } : Color{ 220, 0, 0, 140 };
			for (int i = 0; i < shipSizes[s]; i++) {
				int pr = horizontal ? r : r + i;
				int pc = horizontal ? c + i : c;
				if (pr < SIZE && pc < SIZE)
					DrawRectangle(x0 + pc * CELL, BOARD_Y + pr * CELL, CELL, CELL, preview);
			}
			if (ok && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
				row = r;
				col = c;
				action = 1;
			}
		}

		drawCentered("Left click = place     Right click or R = rotate", 605, 22, DARKGRAY);
		if (drawButton(200, 645, 170, 50, "Rotate (R)")) horizontal = !horizontal;
		if (drawButton(390, 645, 170, 50, "Random")) action = 3;
		if (drawButton(580, 645, 170, 50, "Reset")) action = 2;
		EndDrawing();
	}
	return action;
}

bool getTarget(string name1, string name2, char track1[SIZE][SIZE], char track2[SIZE][SIZE],
	bool isPlayer1, string message, int& row, int& col) {

	string attackerName = isPlayer1 ? name1 : name2;
	int shootX = isPlayer1 ? LEFT_X : RIGHT_X;

	while (true) {
		checkWindow();
		bool chosen = false;
		bool quitClicked = false;

		BeginDrawing();
		ClearBackground(BG_COLOR);
		string turnText = attackerName + "'s turn - click on your shots board";
		drawCentered(turnText.c_str(), 25, 32, DARKBLUE);
		drawShotBoards(track1, track2, name1, name2, isPlayer1 ? 0 : 1);
		drawCentered(message.c_str(), 610, 26, DARKGRAY);

		int r, c;
		if (cellAt(shootX, BOARD_Y, r, c)) {
			DrawRectangle(shootX + c * CELL, BOARD_Y + r * CELL, CELL, CELL, Color{ 255, 255, 255, 90 });
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
				row = r;
				col = c;
				chosen = true;
			}
		}
		if (drawButton(20, WIN_H - 60, 140, 40, "Quit")) quitClicked = true;
		EndDrawing();

		if (chosen) return true;
		if (quitClicked && askQuit()) return false;
	}
}

bool getTargetVsComputer(string name, char myBoard[SIZE][SIZE], char myTrack[SIZE][SIZE],
	string message, int& row, int& col) {

	while (true) {
		checkWindow();
		bool chosen = false;
		bool quitClicked = false;

		BeginDrawing();
		ClearBackground(BG_COLOR);
		string turnText = name + "'s turn - click a cell on the enemy waters";
		drawCentered(turnText.c_str(), 25, 32, DARKBLUE);
		drawFleetBoards(myBoard, myTrack, true);
		drawCentered(message.c_str(), 610, 26, DARKGRAY);

		int r, c;
		if (cellAt(RIGHT_X, BOARD_Y, r, c)) {
			DrawRectangle(RIGHT_X + c * CELL, BOARD_Y + r * CELL, CELL, CELL, Color{ 255, 255, 255, 90 });
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
				row = r;
				col = c;
				chosen = true;
			}
		}
		if (drawButton(20, WIN_H - 60, 140, 40, "Quit")) quitClicked = true;
		EndDrawing();

		if (chosen) return true;
		if (quitClicked && askQuit()) return false;
	}
}

void showShotScreen(string name1, string name2, char track1[SIZE][SIZE], char track2[SIZE][SIZE],
	bool isPlayer1, string text) {

	string attackerName = isPlayer1 ? name1 : name2;
	bool done = false;
	while (!done) {
		checkWindow();
		BeginDrawing();
		ClearBackground(BG_COLOR);
		string turnText = attackerName + "'s turn";
		drawCentered(turnText.c_str(), 25, 32, DARKBLUE);
		drawShotBoards(track1, track2, name1, name2, isPlayer1 ? 0 : 1);
		drawCentered(text.c_str(), 610, 26, DARKGRAY);
		drawCentered("Click anywhere to continue", 655, 22, DARKBLUE);
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) done = true;
		EndDrawing();
	}
}

void showFleetScreen(string title, char myBoard[SIZE][SIZE], char myTrack[SIZE][SIZE], string text, bool waitForClick) {
	int frames = 0;
	bool done = false;
	while (!done) {
		checkWindow();
		BeginDrawing();
		ClearBackground(BG_COLOR);
		drawCentered(title.c_str(), 25, 32, DARKBLUE);
		drawFleetBoards(myBoard, myTrack, false);
		drawCentered(text.c_str(), 610, 26, DARKGRAY);
		if (waitForClick) {
			drawCentered("Click anywhere to continue", 655, 22, DARKBLUE);
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) done = true;
		}
		else {
			frames++;
			if (frames > 70) done = true;
		}
		EndDrawing();
	}
}


void showFleet(string name, char board[SIZE][SIZE]) {
	bool done = false;
	while (!done) {
		checkWindow();
		BeginDrawing();
		ClearBackground(BG_COLOR);
		string title = name + "'s fleet";
		drawCentered(title.c_str(), 20, 38, DARKBLUE);
		drawBoard((WIN_W - BOARD_PX) / 2, BOARD_Y, board);
		drawCentered("Fleet locked in!", 605, 26, DARKGREEN);
		if (drawButton(390, 645, 220, 50, "Ready!")) done = true;
		EndDrawing();
	}
}

void showWinner(string winner, string name1, string name2, int shots1, int shots2, string extra, bool good) {
	bool done = false;
	while (!done) {
		checkWindow();
		BeginDrawing();
		ClearBackground(BG_COLOR);
		string winText = winner + " WINS!";
		drawCentered(winText.c_str(), 100, 64, good ? DARKGREEN : RED);
		string line1 = name1 + " fired " + to_string(shots1) + " shots";
		string line2 = name2 + " fired " + to_string(shots2) + " shots";
		drawCentered(line1.c_str(), 210, 28, DARKGRAY);
		drawCentered(line2.c_str(), 250, 28, DARKGRAY);
		drawCentered(extra.c_str(), 320, 28, DARKBLUE);
		if (drawButton(390, 420, 220, 60, "Main Menu")) done = true;
		EndDrawing();
	}
}



void placeShipsManual(string name, char board[SIZE][SIZE], int shipGrid[SIZE][SIZE]) {
	int s = 0;
	bool horizontal = true;
	while (s < NUM_SHIPS) {
		int row = 0, col = 0;
		int action = getShipPlacement(name, board, s, row, col, horizontal);

		if (action == 1) {
			placeShip(board, shipGrid, row, col, shipSizes[s], horizontal, s);
			s++;
		}
		else if (action == 2) {
			initBoard(board);
			initShipGrid(shipGrid);
			s = 0;
		}
		else {
			initBoard(board);
			initShipGrid(shipGrid);
			placeShipsRandom(board, shipGrid);
			s = NUM_SHIPS;
		}
	}
}

void setupFleet(string name, char board[SIZE][SIZE], int grid[SIZE][SIZE]) {
	placeShipsManual(name, board, grid);
	showFleet(name, board);
}

bool playTurn(string name1, string name2,
	char track1[SIZE][SIZE], char track2[SIZE][SIZE],
	char enemyBoard[SIZE][SIZE], int enemyGrid[SIZE][SIZE],
	int enemyHealth[NUM_SHIPS], int& shots, bool isPlayer1, bool& quit) {

	string attackerName = isPlayer1 ? name1 : name2;
	string message = attackerName + ", fire away!";
	bool turnOver = false;

	while (!turnOver) {
		int row, col;
		if (!getTarget(name1, name2, track1, track2, isPlayer1, message, row, col)) {
			quit = true;
			return false;
		}

		int sunkShip = -1;
		int result;
		if (isPlayer1)
			result = fireShot(enemyBoard, track1, enemyGrid, enemyHealth, row, col, sunkShip);
		else
			result = fireShot(enemyBoard, track2, enemyGrid, enemyHealth, row, col, sunkShip);

		if (result == SHOT_REPEAT) {
			message = "You already fired there!";
			continue;
		}

		shots++;

		if (result == SHOT_MISS) {
			showShotScreen(name1, name2, track1, track2, isPlayer1, "Miss! Turn over.");
			turnOver = true;
		}
		else {
			if (allShipsSunk(enemyHealth)) {
				showShotScreen(name1, name2, track1, track2, isPlayer1, "You sank the " + shipNames[sunkShip] + "!");
				return true;
			}

			if (result == SHOT_HIT)
				message = "Hit! Fire again!";
			else
				message = "You sank the " + shipNames[sunkShip] + "! Fire again!";
		}
	}

	return false;
}

void playPvP() {
	string name1 = getName("Player 1, enter your name", "Player1");
	string name2 = getName("Player 2, enter your name", "Player2");

	// Player 1's data
	char board1[SIZE][SIZE];
	char track1[SIZE][SIZE];
	int grid1[SIZE][SIZE];
	int health1[NUM_SHIPS];

	// Player 2's data
	char board2[SIZE][SIZE];
	char track2[SIZE][SIZE];
	int grid2[SIZE][SIZE];
	int health2[NUM_SHIPS];

	initBoard(board1);  initBoard(track1);  initShipGrid(grid1);  initShipHealth(health1);
	initBoard(board2);  initBoard(track2);  initShipGrid(grid2);  initShipHealth(health2);

	waitForPlayer(name1);
	setupFleet(name1, board1, grid1);
	waitForPlayer(name2);
	setupFleet(name2, board2, grid2);

	int shots1 = 0, shots2 = 0;
	string winner = "";
	bool quit = false;

	while (winner == "") {
		if (playTurn(name1, name2, track1, track2, board2, grid2, health2, shots1, true, quit)) {
			winner = name1;
			break;
		}
		if (quit) return;

		if (playTurn(name1, name2, track1, track2, board1, grid1, health1, shots2, false, quit)) {
			winner = name2;
		}
		if (quit) return;
	}

	showWinner(winner, name1, name2, shots1, shots2, "", true);
}

// the player's turn against the computer. Returns true if this shot sank the last enemy ship.
bool playerTurnVsComputer(string name, char myBoard[SIZE][SIZE], char myTrack[SIZE][SIZE],
	char cBoard[SIZE][SIZE], int cGrid[SIZE][SIZE], int cHealth[NUM_SHIPS], int& shots, bool& quit) {

	string message = "Fire away!";
	bool turnOver = false;

	while (!turnOver) {
		int row, col;
		if (!getTargetVsComputer(name, myBoard, myTrack, message, row, col)) {
			quit = true;
			return false;
		}

		int sunkShip = -1;
		int result = fireShot(cBoard, myTrack, cGrid, cHealth, row, col, sunkShip);

		if (result == SHOT_REPEAT) {
			message = "You already fired there!";
			continue;
		}

		shots++;

		if (result == SHOT_MISS) {
			showFleetScreen(name + "'s turn", myBoard, myTrack, "Miss! Turn over.", true);
			turnOver = true;
		}
		else {
			if (allShipsSunk(cHealth)) {
				showFleetScreen(name + "'s turn", myBoard, myTrack, "You sank the " + shipNames[sunkShip] + "!", true);
				return true;
			}

			if (result == SHOT_HIT)
				message = "Hit! Fire again!";
			else
				message = "You sank the " + shipNames[sunkShip] + "! Fire again!";
		}
	}

	return false;
}

bool computerTurn(int level, char myBoard[SIZE][SIZE], char myTrack[SIZE][SIZE],
	char cTrack[SIZE][SIZE], int myGrid[SIZE][SIZE], int myHealth[NUM_SHIPS], int& shots) {

	bool turnOver = false;

	while (!turnOver) {
		int row = 0, col = 0;
		computerChooseShot(level, cTrack, myGrid, myHealth, row, col);

		int sunkShip = -1;
		int result = fireShot(myBoard, cTrack, myGrid, myHealth, row, col, sunkShip);
		shots++;

		string text = string("Computer fires at ") + char('A' + row) + to_string(col) + "... ";
		if (result == SHOT_MISS)
			text += "Miss! Your turn.";
		else if (result == SHOT_HIT)
			text += "It hit one of your ships!";
		else
			text += "It sank your " + shipNames[sunkShip] + "!";
		showFleetScreen("Computer's turn", myBoard, myTrack, text, false);

		if (result == SHOT_MISS)
			turnOver = true;
		else if (allShipsSunk(myHealth))
			return true;
	}

	return false;
}

void playPvC() {
	string name = getName("Enter your name", "Player");
	int level = getLevel();

	char myBoard[SIZE][SIZE];
	char myTrack[SIZE][SIZE];
	int myGrid[SIZE][SIZE];
	int myHealth[NUM_SHIPS];

	char cBoard[SIZE][SIZE];
	char cTrack[SIZE][SIZE];
	int cGrid[SIZE][SIZE];
	int cHealth[NUM_SHIPS];

	initBoard(myBoard);  initBoard(myTrack);  initShipGrid(myGrid);  initShipHealth(myHealth);
	initBoard(cBoard);  initBoard(cTrack);  initShipGrid(cGrid);  initShipHealth(cHealth);

	setupFleet(name, myBoard, myGrid);
	placeShipsRandom(cBoard, cGrid);

	int myShots = 0, compShots = 0;
	string winner = "";
	bool playerWon = false;
	bool quit = false;

	while (winner == "") {
		if (playerTurnVsComputer(name, myBoard, myTrack, cBoard, cGrid, cHealth, myShots, quit)) {
			winner = name;
			playerWon = true;
			break;
		}
		if (quit) return;

		if (computerTurn(level, myBoard, myTrack, cTrack, myGrid, myHealth, compShots)) {
			winner = "Computer";
		}
	}

	string extra = "";
	if (playerWon) {
		int scoreRank = addScore(name, myShots, level);
		if (scoreRank > 0)
			extra = "New high score! Rank #" + to_string(scoreRank) + " (saved in highscores.txt)";
		else
			extra = "Nice win, but it did not make the top 10.";
	}
	else {
		extra = "The computer won this time - no score saved.";
	}

	showWinner(winner, name, "Computer", myShots, compShots, extra, playerWon);
}

int main()
{
	InitWindow(WIN_W, WIN_H, "Battleship: Naval Strike!");
	SetTargetFPS(60);
	SetExitKey(KEY_NULL);
	srand(time(0));
	loadScores();

	int choice;
	do {
		choice = getMenuChoice();

		switch (choice)
		{
		case 1:
			playPvP();
			break;
		case 2:
			playPvC();
			break;
		case 3:
			showInstructions();
			break;
		case 4:
			showHighScores();
			break;
		}

	} while (choice != 5);

	CloseWindow();
	return 0;
}