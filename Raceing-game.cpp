#include <windows.h>
#include <conio.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
using namespace std;

// ================= CONFIG =================
const int NUM_LANES     = 3;
const int LANE_WIDTH    = 7;
const int SPRITE_WIDTH  = 5;                                // width of car/obstacle shapes
const int ROAD_LEFT     = 10;                              // x of left border
const int ROAD_INNER    = ROAD_LEFT + 1;                    // x where lanes start
const int ROAD_WIDTH    = NUM_LANES * LANE_WIDTH;           // interior width
const int ROAD_RIGHT    = ROAD_INNER + ROAD_WIDTH;          // x of right border
const int ROAD_TOP      = 4;                                // y of top border
const int ROAD_HEIGHT   = 18;                               // interior rows
const int ROAD_BOTTOM   = ROAD_TOP + ROAD_HEIGHT + 1;       // y of bottom border
const int CAR_ROW       = ROAD_TOP + ROAD_HEIGHT - 2;       // top row of car (2-row sprite)
const int MAX_OBS       = 5;
const string HS_FILE    = "highscore.txt";

// colors (Windows console attributes)
const int C_CYAN    = 11;
const int C_MAGENTA = 13;
const int C_YELLOW  = 14;
const int C_RED     = 12;
const int C_GREEN   = 10;
const int C_GREY    = 8;
const int C_WHITE   = 15;

struct Obstacle {
    int lane;
    int y;
    bool active;
    int color;
};

void gotoxy(int x, int y) {
    COORD c; c.X = (SHORT)x; c.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void hideCursor(bool hide) {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 25;
    info.bVisible = !hide;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

int spriteX(int lane) {
    return ROAD_INNER + lane * LANE_WIDTH + (LANE_WIDTH - SPRITE_WIDTH) / 2;
}

int loadHighScore() {
    ifstream fin(HS_FILE);
    int hs = 0;
    if (fin) fin >> hs;
    fin.close();
    return hs;
}

void saveHighScore(int hs) {
    ofstream fout(HS_FILE);
    fout << hs;
    fout.close();
}

void drawTitle() {
    system("cls");
    setColor(C_MAGENTA);
    gotoxy(6, 3);  cout << "======================================";
    gotoxy(6, 5);  cout << "   N E O N   D R I F T   R A C E R";
    gotoxy(6, 7);  cout << "======================================";
    setColor(C_CYAN);
    gotoxy(10, 10); cout << "<-  ->  : change lane";
    gotoxy(10, 11); cout << "P       : pause / resume";
    gotoxy(10, 12); cout << "ESC     : quit";
    setColor(C_YELLOW);
    gotoxy(8, 15); cout << "Press ENTER to start...";
    setColor(C_WHITE);
    while (_getch() != 13) { /* wait for enter */ }
}

void drawBorders() {
    setColor(C_CYAN);
    // top & bottom
    gotoxy(ROAD_LEFT, ROAD_TOP);
    cout << "+";
    for (int i = 0; i < ROAD_WIDTH; i++) cout << "=";
    cout << "+";
    gotoxy(ROAD_LEFT, ROAD_BOTTOM);
    cout << "+";
    for (int i = 0; i < ROAD_WIDTH; i++) cout << "=";
    cout << "+";
    // sides + lane dividers
    setColor(C_GREY);
    for (int y = ROAD_TOP + 1; y <= ROAD_BOTTOM - 1; y++) {
        setColor(C_CYAN);
        gotoxy(ROAD_LEFT, y);  cout << "|";
        gotoxy(ROAD_RIGHT, y); cout << "|";
        setColor(C_GREY);
        for (int l = 1; l < NUM_LANES; l++) {
            gotoxy(ROAD_INNER + l * LANE_WIDTH, y);
            cout << ((y % 2 == 0) ? ":" : " ");
        }
    }
}

void drawHUD(int score, int highScore, int speedLevel, bool paused) {
    setColor(C_YELLOW);
    gotoxy(2, 1);
    cout << "SCORE: " << score << "    ";
    gotoxy(20, 1);
    cout << "HIGH: " << highScore << "    ";
    gotoxy(36, 1);
    cout << "SPEED: " << speedLevel << "  ";
    setColor(C_MAGENTA);
    gotoxy(2, 2);
    cout << "======= NEON DRIFT RACER =======";
    setColor(C_RED);
    gotoxy(2, ROAD_BOTTOM + 2);
    cout << (paused ? "** PAUSED - press P to resume **   " : "                                    ");
}

void eraseCell(int x, int y) {
    gotoxy(x, y);
    cout << "     "; // SPRITE_WIDTH spaces
}

void eraseCar(int lane) {
    int x = spriteX(lane);
    eraseCell(x, CAR_ROW);
    eraseCell(x, CAR_ROW + 1);
}

void drawCar(int lane) {
    setColor(C_GREEN);
    int x = spriteX(lane);
    gotoxy(x, CAR_ROW);     cout << "  A  ";
    gotoxy(x, CAR_ROW + 1); cout << "<___>";
}

void eraseObstacle(Obstacle &ob) {
    int x = spriteX(ob.lane);
    eraseCell(x, ob.y);
    eraseCell(x, ob.y + 1);
}

void drawObstacle(Obstacle &ob) {
    setColor(ob.color);
    int x = spriteX(ob.lane);
    gotoxy(x, ob.y);       cout << "/###\\";
    gotoxy(x, ob.y + 1);   cout << "\\###/";
}

int main() {
    srand((unsigned)time(0));
    hideCursor(true);

    int highScore = loadHighScore();

    drawTitle();
    system("cls");
    drawBorders();

    int carLane = 1;
    int prevCarLane = carLane;
    int score = 0;
    int delay = 120;      // ms per tick, decreases as speed increases
    int spawnCounter = 0;
    int spawnThreshold = 14;
    bool paused = false;
    bool gameOver = false;

    Obstacle obs[MAX_OBS];
    for (int i = 0; i < MAX_OBS; i++) obs[i].active = false;

    drawHUD(score, highScore, 1, false);
    drawCar(carLane);

    while (!gameOver) {
        // ---- input ----
        if (_kbhit()) {
            int key = _getch();
            if (key == 224 || key == 0) { // arrow key prefix (varies by keyboard)
                int arrow = _getch();
                if (!paused) {
                    if (arrow == 75 && carLane > 0) carLane--;             // left
                    if (arrow == 77 && carLane < NUM_LANES - 1) carLane++; // right
                }
            } else if (key == 'p' || key == 'P') {
                paused = !paused;
                drawHUD(score, highScore, 1 + score / 50, paused);
            } else if (key == 27) { // ESC
                gameOver = true;
                break;
            }
        }

        if (paused) {
            Sleep(80);
            continue;
        }

        // ---- move car (erase old, draw new) ----
        if (carLane != prevCarLane) {
            eraseCar(prevCarLane);
            drawCar(carLane);
            prevCarLane = carLane;
        }

        // ---- spawn obstacles ----
        spawnCounter++;
        if (spawnCounter >= spawnThreshold) {
            spawnCounter = 0;
            for (int i = 0; i < MAX_OBS; i++) {
                if (!obs[i].active) {
                    obs[i].active = true;
                    obs[i].lane = rand() % NUM_LANES;
                    obs[i].y = ROAD_TOP + 1;
                    obs[i].color = (rand() % 2 == 0) ? C_RED : C_MAGENTA;
                    break;
                }
            }
        }

        // ---- move obstacles ----
        for (int i = 0; i < MAX_OBS; i++) {
            if (!obs[i].active) continue;
            eraseObstacle(obs[i]);
            obs[i].y++;

            if (obs[i].y + 1 >= ROAD_BOTTOM) {
                obs[i].active = false;
                score += 10;
                if (score % 50 == 0 && delay > 40) delay -= 5;
                if (score % 50 == 0 && spawnThreshold > 8) spawnThreshold--;
                drawHUD(score, highScore, 1 + score / 50, false);
                continue;
            }

            // collision check (row-range overlap, same lane)
            if (obs[i].lane == carLane &&
                obs[i].y <= CAR_ROW + 1 && obs[i].y + 1 >= CAR_ROW) {
                gameOver = true;
            }

            drawObstacle(obs[i]);
        }

        Sleep(delay);
    }

    // ---- game over screen ----
    if (score > highScore) {
        highScore = score;
        saveHighScore(highScore);
    }

    system("cls");
    setColor(C_RED);
    gotoxy(10, 8);  cout << "=====================================";
    gotoxy(10, 10); cout << "         G A M E   O V E R";
    gotoxy(10, 12); cout << "=====================================";
    setColor(C_YELLOW);
    gotoxy(14, 15); cout << "Final Score : " << score;
    gotoxy(14, 16); cout << "High Score  : " << highScore;
    setColor(C_CYAN);
    gotoxy(10, 19); cout << "Press R to Retry or ESC to Quit...";
    setColor(C_WHITE);

    int c;
    while (true) {
        c = _getch();
        if (c == 'r' || c == 'R') {
            hideCursor(true);
            return main(); // restart the game
        }
        if (c == 27) break;
    }

    hideCursor(false);
    return 0;
}
