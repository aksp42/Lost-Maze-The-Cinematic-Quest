#include <iostream>
#include <conio.h>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <windows.h>
#include <fstream>
#include "globals.h"

using namespace std;
using namespace std::chrono;

const int ROWS3 = 15, COLS3 = 40;
char maze3[ROWS3][COLS3 + 1];
char baseMaze3[ROWS3][COLS3 + 1] = {
    "|--------------------------------------|",
    "|      )   *   |   M   )   *   |     t |",
    "| |ooo|oooooooooooooooooooooooooo|ooo| |",
    "| |   | ooooo        )     )     |   | |",
    "| |ooo|oooooooooooooooooooooooooo|ooo| |",
    "| |   )     )     |     |     )     )  |",
    "| |ooo|  t  )     |     )     |ooo|    |",
    "| |   |oooooooooooooooooooooooooo|   | |",
    "| |ooo|XXXXXXGXXXXXooooooooooooo|ooo|  |",
    "| |   |     |     )     |     )  |   | |",
    "| |ooo|     )     |     )     |ooo|    |",
    "| |   |ooooooooooooooooooooooTooooooo| |",
    "| |       )     |     )     |        | |",
    "| |   )       )     |     )     )    | |",
    "|--------------------------------------|"
};

int px3 = 1, py3 = 1;
int moveCount3 = 0;
const int MAX_MOVES = 92;
bool gateUnlocked3 = false;
bool treasureFound3 = false;
steady_clock::time_point startTime3;

void resetLevel3() {
    for (int i = 0; i < ROWS3; i++)
        for (int j = 0; j < COLS3; j++)
            maze3[i][j] = baseMaze3[i][j];

    px3 = 1; py3 = 1;
    moveCount3 = 0;
    gateUnlocked3 = false;
    treasureFound3 = false;
    lifeLevel2 = max(lifeLevel2, 1);
    startTime3 = steady_clock::now();
}

void drawMaze3() {
    clearScreen();
    cout << "=========== LEVEL 3 ===========\n";
    for (int i = 0; i < ROWS3; i++) {
        for (int j = 0; j < COLS3; j++)
            cout << ((i == px3 && j == py3) ? 'P' : maze3[i][j]);
        cout << '\n';
    }

    auto now = steady_clock::now();
    int totalSeconds = duration_cast<seconds>(now - startTime3).count();

    cout << "\n----------------------------------------";
    cout << "\nLife: " << lifeLevel2
         << " | Hammer: " << hammerLevel
         << " | Torch: " << torchLevel
         << " | Keys: " << keyLevel
         << " | Moves: " << moveCount3 << "/" << MAX_MOVES;
    cout << "\nTime: " << totalSeconds / 60 << "m " << totalSeconds % 60 << "s";
    cout << "\n----------------------------------------";
    cout << "\nUse Arrow Keys to Move | T = Torch | Q = Quit\n";
    cout << flush;
}

void useTorch3() {
    if (torchLevel <= 0) {
        cout << "\nNo torches left.\n";
        return;
    }

    int cleared = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = px3 + dx, ny = py3 + dy;
            if (nx >= 0 && nx < ROWS3 && ny >= 0 && ny < COLS3 &&
                maze3[nx][ny] == 'o' && cleared < 3) {
                maze3[nx][ny] = ' ';
                cleared++;
            }
        }
    }

    torchLevel--;
    cout << "\nTorch used. Cleared " << cleared << " fog tiles.\n";
}

bool movePlayer3(int dx, int dy) {
    int nx = px3 + dx, ny = py3 + dy;
    if (nx < 0 || nx >= ROWS3 || ny < 0 || ny >= COLS3) return true;

    char nextTile = maze3[nx][ny];

    // Block movement into 'X' unless gate is unlocked
    if (nextTile == 'X') {
        cout << "\nThis path is blocked. You must unlock the gate to proceed.\n";
        return true;
    }

    switch (nextTile) {
        case '-': case '|':
            if (lifeLevel2 > 0) {
                lifeLevel2--;
                maze3[nx][ny] = ' ';
                cout << "\nYou hit a solid wall. Life reduced to " << lifeLevel2 << ".\n";
            } else {
                drawMaze3();
                cout << "\nYou hit a solid wall with no life left. Game Over.\n";
                cout << "\n========================================";
                cout << "\nYou ran out in Level 3.";
                cout << "\nBetter luck next time!";
                cout << "\n========================================";
                cout << "\nPress Enter to return to menu...";
                cin.ignore(); cin.get();
                return false;
            }
            return true;

        case ')':
            if (hammerLevel > 0) {
                hammerLevel--;
                maze3[nx][ny] = ' ';
                cout << "\nHammer used. Breakable wall removed.\n";
            } else {
                cout << "\nThis wall is breakable only with a hammer. You can't pass.\n";
                return true;
            }
            return true;

        case 'o':
            cout << "\nFog blocks the way. Use torch.\n";
            return true;

        case 't':
            torchLevel++;
            cout << "\nTorch collected. Total: " << torchLevel << '\n';
            maze3[nx][ny] = ' ';
            break;

        case '*':
            if (lifeLevel2 < 3) {
                lifeLevel2++;
                cout << "\nBooster collected. Life: " << lifeLevel2 << '\n';
            } else {
                cout << "\nBooster ignored. Already at max life.\n";
            }
            maze3[nx][ny] = ' ';
            break;

        case 'M':
            hammerLevel += 2;
            cout << "\nMystery box opened. +2 hammers. Total: " << hammerLevel << '\n';
            maze3[nx][ny] = ' ';
            break;

        case 'G':
            if (keyLevel > 0) {
                keyLevel--;
                gateUnlocked3 = true;
                cout << "\nGate unlocked using a key. Remaining keys: " << keyLevel << "\n";

                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        int gx = nx + dx;
                        int gy = ny + dy;
                        if (gx >= 0 && gx < ROWS3 && gy >= 0 && gy < COLS3) {
                            if (maze3[gx][gy] == 'X' || maze3[gx][gy] == 'G') {
                                maze3[gx][gy] = ' ';
                            }
                        }
                    }
                }

                maze3[px3][py3] = ' ';
                px3 = nx;
                py3 = ny;
                maze3[px3][py3] = 'P';
                drawMaze3();
                return true;
            } else {
                cout << "\nGate is locked. You need a key.\n";
                return true;
            }

        case 'T': {
            treasureFound3 = true;
            auto now = steady_clock::now();
            int totalSeconds = duration_cast<seconds>(now - startTime3).count();

            maze3[px3][py3] = ' ';
            px3 = nx;
            py3 = ny;

            drawMaze3();
            cout << "\nYou found the treasure! Level 3 Complete.\n"
                 << "========================================\n"
                 << "Moves Used : " << moveCount3 << "/" << MAX_MOVES << '\n'
                 << "Life Left  : " << lifeLevel2 << '\n'
                 << "Torches    : " << torchLevel << '\n'
                 << "Hammers    : " << hammerLevel << '\n'
                 << "Keys       : " << keyLevel << '\n'
                 << "Time Taken : " << totalSeconds << " seconds\n"
                 << "========================================\n";

            try {
                recordScore(3, moveCount3, lifeLevel2, torchLevel, hammerLevel, keyLevel, true, totalSeconds);
            } catch (...) {
                cerr << "Failed to record score.\n";
            }

            ofstream save("save_" + playerName + ".txt");
            save << lifeLevel2 << " " << torchLevel << " " << hammerLevel << " " << keyLevel << "\n";
            save.close();

            cout << "\nPress Enter to return to main menu...";
            cin.ignore(); cin.get();

            cout << "\nFarewell, " << playerName << ". Your quest is complete.\n";
            return false;
        }
    }

    // Final movement update
    maze3[px3][py3] = ' ';
    px3 = nx;
    py3 = ny;
    maze3[px3][py3] = 'P';
    moveCount3++;

    if (moveCount3 > MAX_MOVES) {
        drawMaze3();
        cout << "\nYou ran out of moves. (" << MAX_MOVES << " max)\n";
        cout << "\n========================================";
        cout << "\nYou ran out in Level 3.";
        cout << "\nBetter luck next time!";
        cout << "\n========================================";
        cout << "\nPress Enter to return to menu...";
        cin.ignore(); cin.get();
        return false;
    }

    drawMaze3();
    return true;
}


void level3(string playerNameInput) {
    loadPreviousStats(playerNameInput);
    resetLevel3();
    drawMaze3();

    bool playing = true;
    while (playing) {
        if (_kbhit()) {
            int input = _getch();

            if (input == 'Q' || input == 'q') break;

            if (input == 'T' || input == 't') {
                useTorch3();
                drawMaze3();
                continue;
            }

            if (input == -32 || input == 224) {
                char arrow = _getch();
                switch (arrow) {
                    case 72: playing = movePlayer3(-1, 0); break; // Up
                    case 80: playing = movePlayer3(1, 0);  break; // Down
                    case 75: playing = movePlayer3(0, -1); break; // Left
                    case 77: playing = movePlayer3(0, 1);  break; // Right
                }

                if (!playing) break;
                drawMaze3();
            }
        }

        this_thread::sleep_for(milliseconds(10));
    }
}
