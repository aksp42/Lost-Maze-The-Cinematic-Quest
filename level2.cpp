#include <iostream>
#include <conio.h>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <windows.h>
#include "globals.h"

using namespace std;
using namespace std::chrono;
extern void level3(std::string playerName);

const int ROWS2 = 12, COLS2 = 30;
char baseMaze2[ROWS2][COLS2 + 1] = {
    "|----------------------------|",
    "|P   |     t     |     |   t |",
    "| |  |  #  |  #  |    |  | | |",
    "| |     |    |     |     |   |",
    "| |  #  |  *  |  #     |     |",
    "| |  |  |  |  |  |  |  |   | |",
    "|     |   t #    |  M  |   | |",
    "| |  |  |     |XXXGXXX|   |  |",
    "| |     |     |  #  |    | | |",
    "| |  |  |     |  *  |     |  |",
    "|     K     |     |  T  |    |",
    "|----------------------------|"
};

char maze2[ROWS2][COLS2 + 1];
int px2, py2, moves2;
steady_clock::time_point startTime2;

void resetLevel2() {
    for (int i = 0; i < ROWS2; i++)
        for (int j = 0; j < COLS2; j++)
            maze2[i][j] = baseMaze2[i][j];

    px2 = 1;
    py2 = 1;
    moves2 = 0;
    lifeLevel2 = lifeLevel1;
    startTime2 = steady_clock::now();
}

void drawMaze2() {
    clearScreen();
    cout << "\n=========== LOST MAZE - LEVEL 2 ===========\n";
    for (int i = 0; i < ROWS2; i++) {
        for (int j = 0; j < COLS2; j++) {
            cout << ((i == px2 && j == py2) ? 'P' : maze2[i][j]);
        }
        cout << "\n";
    }

    auto now = steady_clock::now();
    int totalSeconds = duration_cast<seconds>(now - startTime2).count();

    cout << "\n--------------------------------------------";
    cout << "\nLife: " << lifeLevel2
         << "   Torch: " << torchLevel
         << "   Key: " << keyLevel
         << "   Hammer: " << hammerLevel;
    cout << "\nMoves: " << moves2;
    cout << "\nTime: " << totalSeconds / 60 << "m " << totalSeconds % 60 << "s";
    cout << "\n--------------------------------------------";
    cout << "\nUse Arrow Keys to Move| Q = Quit\n";
    cout << flush;
}

bool movePlayer2(char dir) {
    int nx = px2, ny = py2;
    if (dir == 'U') nx--;
    else if (dir == 'D') nx++;
    else if (dir == 'L') ny--;
    else if (dir == 'R') ny++;

    if (nx < 0 || nx >= ROWS2 || ny < 0 || ny >= COLS2)
        return true;

    char nextTile = maze2[nx][ny];

    // Deadly hurdle
    if (nextTile == '#') {
        maze2[px2][py2] = ' ';
        px2 = nx; py2 = ny;
        drawMaze2();
        cout << "\nYou hit a deadly hurdle. Game Over.\n";
        cout << "\nYou ran out in Level 2.";
        cout << "\nBetter luck next time!";
        cout << "\n========================================";
        cout << "\nPress Enter to return to menu...";
        cin.ignore(); cin.get();
        return false;
    }

    // Wall logic
    if (nextTile == '|' || nextTile == '-') {
        if (hammerLevel > 0) {
            hammerLevel--;
            cout << "\nWall blocked your way. Hammer used. Remaining hammers: " << hammerLevel << "\n";
            maze2[nx][ny] = ' ';
        } else if (lifeLevel2 > 0) {
            lifeLevel2--;
            cout << "\nYou hit a wall. Life reduced to " << lifeLevel2 << ".\n";
        } else {
            maze2[px2][py2] = ' ';
            px2 = nx; py2 = ny;
            drawMaze2();
            cout << "\nYou hit a wall with no life left. Game Over.\n";
            cout << "\n========================================";
            cout << "\nYou ran out in Level 2.";
            cout << "\nBetter luck next time!";
            cout << "\n========================================";
            cout << "\nPress Enter to return to menu...";
            cin.ignore(); cin.get();
            return false;
        }
        return true;
    }

    // Key collection
    if (nextTile == 'K') {
        keyLevel++;
        cout << "\nKey collected! Total keys: " << keyLevel << "\n";
        maze2[nx][ny] = ' ';
    }

    // Gate logic
    // Block movement into 'X' tiles unless cleared by gate
if (nextTile == 'X') {
    cout << "\nThis path is blocked. You must unlock the gate to proceed.\n";
    return true;
}

// Gate logic
if (nextTile == 'G') {
    if (keyLevel > 0) {
        keyLevel--;
        cout << "\nGate unlocked using a key. Remaining keys: " << keyLevel << "\n";

        // Remove all surrounding G and X tiles
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                int gx = nx + dx;
                int gy = ny + dy;
                if (gx >= 0 && gx < ROWS2 && gy >= 0 && gy < COLS2) {
                    if (maze2[gx][gy] == 'X' || maze2[gx][gy] == 'G') {
                        maze2[gx][gy] = ' ';
                    }
                }
            }
        }

        // Clear the gate tile itself
        maze2[nx][ny] = ' ';
    } else {
        cout << "\nGate is locked. You need a key.\n";
        return true; // Block movement
    }
}


    // Booster
    if (nextTile == '*') {
        if (lifeLevel2 < 3) {
            lifeLevel2++;
            cout << "\nBooster collected! Life is now " << lifeLevel2 << ".\n";
        } else {
            cout << "\nBooster ignored — already at max life.\n";
        }
        maze2[nx][ny] = ' ';
    }

    // Mystery box
    if (nextTile == 'M') {
        hammerLevel += 2;
        cout << "\nMystery box opened! You received 2 hammers.\n";
        maze2[nx][ny] = ' ';
    }

    // Torch
    if (nextTile == 't') {
        torchLevel++;
        cout << "\nTorch acquired! Total torches: " << torchLevel << "\n";
        maze2[nx][ny] = ' ';
    }

    // Level complete
    if (nextTile == 'T') {
        int totalSeconds = duration_cast<seconds>(steady_clock::now() - startTime2).count();
        maze2[px2][py2] = ' ';
        px2 = nx; py2 = ny;
        drawMaze2();
        cout << "\n========================================";
        cout << "\nCongratulations! You have completed Level 2!";
        cout << "\n========================================";
        cout << "\n- Total Moves Used: " << moves2;
        cout << "\n- Life Remaining: " << lifeLevel2;
        cout << "\n- Torches: " << torchLevel;
        cout << "\n- Keys: " << keyLevel;
        cout << "\n- Hammers: " << hammerLevel;
        cout << "\n- Time Taken: " << totalSeconds << " seconds";
        cout << "\n========================================";
        cout << "\nProceeding to Level 3...";
        cout << "\n========================================\n";

        try {
            recordScore(2, moves2, lifeLevel2, torchLevel, hammerLevel, keyLevel, true, totalSeconds);
        } catch (...) {
            cerr << "Failed to record score.\n";
        }

        ofstream save("save_" + playerName + ".txt");
        save << lifeLevel2 << " " << torchLevel << " " << hammerLevel << " " << keyLevel << "\n";
        save.close();

        cout << "\nPress Enter to continue to Level 3...";
        cin.ignore(); cin.get();
        level3(playerName);
        return false;
    }

    // Final movement update
    maze2[px2][py2] = ' ';
    px2 = nx; py2 = ny;
    maze2[px2][py2] = 'P';
    moves2++;
    return true;
}
void level2(string playerNameInput) {
    loadPreviousStats(playerNameInput);
    resetLevel2();
    drawMaze2();

    while (true) {
        if (_kbhit()) {
            int input = _getch();
            if (input == 'Q' || input == 'q') return;

            bool running = true;
            if (input == -32 || input == 224) {
                char arrow = _getch();
                switch (arrow) {
                    case 72: running = movePlayer2('U'); break;
                    case 80: running = movePlayer2('D'); break;
                    case 75: running = movePlayer2('L'); break;
                    case 77: running = movePlayer2('R'); break;
                }

                if (!running) break;
                drawMaze2();
            }
        }

        this_thread::sleep_for(milliseconds(10));
    }
}
