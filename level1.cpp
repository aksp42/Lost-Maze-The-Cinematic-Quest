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
extern void level2(std::string playerName);

const int ROWS1 = 10, COLS1 = 25;
char baseMaze1[ROWS1][COLS1 + 1] = {
    
    "|-----------------------|",
    "|P  |   |     #   |    T|",
    "| | | | | | | | | | | | |",
    "| |     |   |     | | | |",
    "| | # |   *   | #   |   |",
    "| | | | | | | | | | | | |",
    "|   #   |     #   |     |",
    "| | | | | | | | | | | | |",
    "|     |     |     |     |",
    "|-----------------------|"
};

char maze1[ROWS1][COLS1 + 1];
int px1, py1, moves1;
steady_clock::time_point startTime1;


void resetLevel1() {
    for (int i = 0; i < ROWS1; i++)
        for (int j = 0; j < COLS1; j++)
            maze1[i][j] = baseMaze1[i][j];
    px1 = 1;
    py1 = 1;
    moves1 = 0;
    startTime1 = steady_clock::now();
}

void drawMaze1() {
    clearScreen();
     cout << "\n=========== LOST MAZE - LEVEL 1 ===========\n";
    for (int i = 0; i < ROWS1; i++) {
        for (int j = 0; j < COLS1; j++) {
            if (i == px1 && j == py1)
                cout << 'P';
            else
                cout << maze1[i][j];
        }
        cout << "\n";
    }

    auto now = steady_clock::now();
    int totalSeconds = duration_cast<seconds>(now - startTime1).count();

    cout << "\n-------------------------------------------";
    cout << "\nLife: " << lifeLevel1 << "   Torch: " << torchLevel
         << "   Key: " << keyLevel << "   Hammer: " << hammerLevel;
    cout << "\nMoves: " << moves1;
    cout << "\nTime: " << totalSeconds / 60 << "m " << totalSeconds % 60 << "s";
    cout << "\n-------------------------------------------";
    cout << "\nUse Arrow Keys to Move | Press Q to Quit\n";
    cout << flush;
}

bool movePlayer1(char dir) {
    int nx = px1, ny = py1;
    if (dir == 'U') nx--;
    if (dir == 'D') nx++;
    if (dir == 'L') ny--;
    if (dir == 'R') ny++;

    if (nx < 0 || nx >= ROWS1 || ny < 0 || ny >= COLS1)
        return true;

    moves1++;
    char nextTile = maze1[nx][ny];

    if (nextTile == '#') {
    cout << "\nYou hit a deadly hurdle. Game Over.\n";
    cout << "\n========================================";
    cout << "\nYou ran out in Level 1.";
    cout << "\nBetter luck next time!";
    cout << "\n========================================";
    cout << "\nPress Enter to return to menu...";
    cin.ignore();
    cin.get();
    return false;
}


    if (nextTile == '|' || nextTile == '-') {
    if (lifeLevel1 > 0) {
        lifeLevel1--;
        cout << "\nYou hit a wall. Life reduced to " << lifeLevel1 << ".\n";
        return true;
    } else {
        cout << "\nYou hit a wall with no life left. Game Over.\n";
        cout << "\n========================================";
        cout << "\nYou ran out in Level 1.";
        cout << "\nBetter luck next time!";
        cout << "\n========================================";
        cout << "\nPress Enter to return to menu...";
        cin.ignore();
        cin.get();
        return false;
    }
}


    if (nextTile == '*') {
        if (lifeLevel1 < 3) {
            lifeLevel1++;
            cout << "\nBooster collected! Life is now " << lifeLevel1 << ".\n";
        } else {
            cout << "\nBooster ignored — already at max life.\n";
        }
        maze1[nx][ny] = ' ';
    }

    if (nextTile == 'T') {
        keyLevel++;
        int totalSeconds = duration_cast<seconds>(steady_clock::now() - startTime1).count();

        maze1[px1][py1] = ' ';
        px1 = nx;
        py1 = ny;

        drawMaze1();
        cout << "\n========================================";
        cout << "\nCongratulations! You have completed Level 1!";
        cout << "\nYou found a key inside the treasure!";
        cout << "\n========================================";
        cout << "\n- Total Moves Used: " << moves1;
        cout << "\n- Life Remaining: " << lifeLevel1;
        cout << "\n- Torches: " << torchLevel;
        cout << "\n- Keys: " << keyLevel;
        cout << "\n- Hammers: " << hammerLevel;
        cout << "\n- Time Taken: " << totalSeconds << " seconds";
        cout << "\n========================================";
        cout << "\nProceeding to Level 2...";
        cout << "\n========================================\n";

        try {
            recordScore(1, moves1, lifeLevel1, torchLevel, hammerLevel, keyLevel, true, totalSeconds);
        } catch (...) {
            cerr << "Failed to record score.\n";
        }

        cout << "\nPress Enter to continue to Level 2...";
        cin.ignore();
        cin.get();

        level2(playerName);
        return false;
    }

    maze1[px1][py1] = ' ';
    px1 = nx;
    py1 = ny;
    return true;
}

void level1(string playerName) {
    loadPreviousStats(playerName);
    resetLevel1();
    drawMaze1();

    while (true) {
        if (_kbhit()) {
            int input = _getch();
            if (input == 'Q' || input == 'q') break;

            bool running = true;
            if (input == -32 || input == 224) {
                char arrow = _getch();
                switch (arrow) {
                    case 72: running = movePlayer1('U'); break;
                    case 80: running = movePlayer1('D'); break;
                    case 75: running = movePlayer1('L'); break;
                    case 77: running = movePlayer1('R'); break;
                }
            }

            if (!running) break;
            drawMaze1();
        }

        this_thread::sleep_for(milliseconds(10));
    }
}
