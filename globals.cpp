#include "globals.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <ctime>
#include <windows.h>
#include <mutex>
#include <map>
#include <sstream>

using namespace std;

// -------- Global Definitions --------
string playerName = "";

int lifeLevel1 = 3;
int lifeLevel2 = 3;
int torchLevel = 0;
int keyLevel = 0;
int hammerLevel = 0;

bool exitGame = false;
bool timerRunning = false;

mutex renderMutex;
mutex fileMutex;

// -------- Helper: current date-time string --------
static string currentDateTime() {
    time_t t = time(nullptr);
    tm localT;
#if defined(_WIN32)
    localtime_s(&localT, &t);
#else
    localtime_r(&t, &localT);
#endif
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &localT);
    return string(buf);
}

// -------- recordScore: append score row and update highscore --------
void recordScore(int level, int moves, int life, int torch, int hammer, int key, bool treasureFound, int totalSeconds) {
    string filename = "score_" + playerName + ".csv";
    lock_guard<mutex> lock(fileMutex);

    // Write to personal score file
    ifstream checkFile(filename);
    bool hasHeader = false;
    string firstLine;
    if (getline(checkFile, firstLine)) {
        hasHeader = firstLine.find("Player,Level") != string::npos;
    }
    checkFile.close();

    ofstream ofs(filename, ios::app);
    if (!ofs.is_open()) {
        cerr << "Warning: could not open score file: " << filename << "\n";
        return;
    }

    if (!hasHeader) {
        ofs << "Player,Level,Moves,Life,Torch,Hammer,Key,Treasure,TimeSeconds,Date\n";
    }

    ofs << playerName << ","
        << level << ","
        << moves << ","
        << life << ","
        << torch << ","
        << hammer << ","
        << key << ","
        << (treasureFound ? "Y" : "N") << ","
        << totalSeconds << ","
        << currentDateTime()
        << "\n";

    ofs.close();

    // Update global highscore.csv per level
    map<pair<string, int>, pair<int, int>> highScores;
    ifstream hs("highscore.csv");
    string line;
    getline(hs, line); // skip header if present

    while (getline(hs, line)) {
        stringstream ss(line);
        string name, levelStr, movesStr, timeStr;
        getline(ss, name, ',');
        getline(ss, levelStr, ',');
        getline(ss, movesStr, ',');
        getline(ss, timeStr, ',');

        try {
            int lvl = stoi(levelStr);
            int mv = stoi(movesStr);
            int tm = stoi(timeStr);
            highScores[{name, lvl}] = { mv, tm };
        } catch (...) {}
    }
    hs.close();

    bool isNewHigh = false;
    auto keyPair = make_pair(playerName, level);
    if (!highScores.count(keyPair) ||
        moves < highScores[keyPair].first ||
        (moves == highScores[keyPair].first && totalSeconds < highScores[keyPair].second)) {
        highScores[keyPair] = { moves, totalSeconds };
        isNewHigh = true;
    }

    if (isNewHigh) {
        ofstream hsOut("highscore.csv");
        hsOut << "Player,Level,Moves,TimeSeconds\n";
        for (const auto& [key, score] : highScores) {
            hsOut << key.first << "," << key.second << "," << score.first << "," << score.second << "\n";
        }
        hsOut.close();
        cout << "\n🎉 New High Score in Level " << level << "! You topped your personal best.\n";
    }
}

// -------- moveCursorTo: shared console positioning --------
void moveCursorTo(int x, int y) {
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void clearScreen() {
    COORD topLeft = {0, 0};
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screen;
    DWORD written;

    GetConsoleScreenBufferInfo(console, &screen);
    FillConsoleOutputCharacterA(console, ' ', screen.dwSize.X * screen.dwSize.Y, topLeft, &written);
    FillConsoleOutputAttribute(console, screen.wAttributes, screen.dwSize.X * screen.dwSize.Y, topLeft, &written);
    SetConsoleCursorPosition(console, topLeft);
}

// -------- loadPreviousStats: restore saved inventory --------
void loadPreviousStats(const string &pName) {
    if (pName.empty()) return;
    playerName = pName;

    string fname = "save_" + playerName + ".txt";
    lock_guard<mutex> lock(fileMutex);

    ifstream ifs(fname);
    if (!ifs.is_open()) return;

    int life2 = lifeLevel2;
    int torch = torchLevel;
    int hammer = hammerLevel;
    int key = keyLevel;

    ifs >> life2 >> torch >> hammer >> key;
    if (ifs) {
        lifeLevel2 = life2;
        torchLevel = torch;
        hammerLevel = hammer;
        keyLevel = key;
    }

    ifs.close();
}
