#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <ctime>
#include <algorithm>
#include <thread>
#include <mutex>
#include <limits>
#include <windows.h>
#include <map>
#include <utility>

#include "globals.h"

using namespace std;

// External level functions
extern void level1(string playerName);
extern void level2(string playerName);
extern void level3(string playerName);

// Score structure
struct PlayerScore {
    string name;
    int level;
    int moves;
    int time;
};

// Initialize score file with header
void initializeScoreFile() {
    string filename = "score_" + playerName + ".csv";
    ifstream checkFile(filename);
    bool isEmpty = checkFile.peek() == ifstream::traits_type::eof();
    checkFile.close();

    if (isEmpty) {
        ofstream scoreFile(filename);
        scoreFile << "Player,Level,Moves,Life,Torch,Hammer,Key,Treasure,TimeSeconds,Date\n";
        scoreFile.close();
    }
}

// Load global high scores (best per player per level)
vector<PlayerScore> loadGlobalHighScores() {
    vector<PlayerScore> raw;
    ifstream file("highscore.csv");
    if (!file.is_open()) return raw;

    string line;
    getline(file, line); // skip header

    while (getline(file, line)) {
        stringstream ss(line);
        string name, levelStr, movesStr, timeStr;
        getline(ss, name, ',');
        getline(ss, levelStr, ',');
        getline(ss, movesStr, ',');
        getline(ss, timeStr, ',');

        try {
            raw.push_back({ name, stoi(levelStr), stoi(movesStr), stoi(timeStr) });
        } catch (...) {
            continue;
        }
    }
    file.close();

    // Keep best score per player per level
    map<pair<string, int>, PlayerScore> best;
    for (const auto& s : raw) {
        auto key = make_pair(s.name, s.level);
        if (best.count(key) == 0 || s.moves < best[key].moves || 
            (s.moves == best[key].moves && s.time < best[key].time)) {
            best[key] = s;
        }
    }

    vector<PlayerScore> scores;
    for (const auto& entry : best) scores.push_back(entry.second);

    sort(scores.begin(), scores.end(), [](const PlayerScore& a, const PlayerScore& b) {
        if (a.level != b.level) return a.level < b.level;
        if (a.moves != b.moves) return a.moves < b.moves;
        return a.time < b.time;
    });

    return scores;
}

// Show leaderboard per level
void showRanking(const string& playerName) {
    vector<PlayerScore> scores = loadGlobalHighScores();

    clearScreen();
    cout << "========= GLOBAL LEADERBOARD =========\n";

    for (int lvl = 1; lvl <= 3; lvl++) {
        cout << "\n--- Level " << lvl << " ---\n";
        int count = 0;
        for (const auto& s : scores) {
            if (s.level == lvl) {
                cout << ++count << ". " << s.name 
                     << " - Moves: " << s.moves 
                     << ", Time: " << s.time << "s\n";
                if (count == 3) break;
            }
        }

        // Show player's rank in this level
        int rank = -1;
        for (int i = 0, r = 1; i < scores.size(); i++) {
            if (scores[i].level == lvl) {
                if (scores[i].name == playerName) {
                    rank = r;
                    break;
                }
                r++;
            }
        }

        if (rank == -1)
            cout << "Player '" << playerName << "' not ranked in Level " << lvl << ".\n";
        else if (rank > 3)
            cout << "Your Rank in Level " << lvl << ": " << rank << "\n";
        else
            cout << "You're in the Top " << rank << " for Level " << lvl << "!\n";
    }

    cout << "\nPress Enter to return...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Instructions
void showInstructions() {
    clearScreen();
    cout << "========= INSTRUCTIONS =========\n";
    cout << "Controls:\n";
    cout << " Use Arrow Keys to Move : Move through the maze\n";
    cout << "  T : Use Torch\n";
    cout << "  Q : Quit Game\n\n";

    cout << "Objective:\n";
    cout << "Reach the treasure (T) by solving cinematic puzzles:\n";
    cout << " - Break solid walls using life\n";
    cout << " - Smash breakable walls using hammers\n";
    cout << " - Clear fog using torches\n";
    cout << " - Unlock gates using keys\n";
    cout << " - Collect boosters and mystery boxes\n";
    cout << "\nEvery move counts. Think before you act.\n";
    cout << "\nPress Enter to return...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Credits
void showCredits() {
    clearScreen();
    cout << "========= CREDITS =========\n";
    cout << "Project Head       : Akanksha Singh\n";
    cout << "Game Design        : Akanksha Singh\n";
    cout << "Code & Logic       : Akanksha Singh & Copilot\n";
    cout << "Maze Mechanics     : Cinematic Puzzle Engine\n";
    cout << "ASCII UI Style     : Retro Terminal\n";
    cout << "Level Architecture : Akanksha Singh\n";
    cout << "HUD & Dashboard    : Akanksha Singh\n";
    cout << "Leaderboard Logic  : Akanksha Singh\n";
    cout << "Documentation      : Akanksha Singhk\n";
    cout << "Testing & Polish   : Akanksha Singh\n";
    cout << "\nSpecial Thanks   : Dr. Prem Sagar Sharma\n";
    cout << "\nPress Enter to return...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


// Background autosave thread
void autoSaveThread() {
    while (!exitGame) {
        this_thread::sleep_for(chrono::seconds(10));
        lock_guard<mutex> lock(renderMutex);
        ofstream file("autosave.log", ios::app);
        file << "AutoSave: Player " << playerName << " still playing...\n";
        file.close();
    }
}

// Level launcher
void startLevel(int level) {
    switch (level) {
        case 1: level1(playerName); break;
        case 2: level2(playerName); break;
        case 3: level3(playerName); break;
        default: cout << "Invalid level.\n"; break;
    }
}

// Main Menu
int main() {
    int choice;
    clearScreen();
    cout << "========================================\n";
    cout << "      LOST MAZE: THE CINEMATIC QUEST\n";
    cout << "========================================\n\n";
    cout << "Enter your name: ";
    getline(cin, playerName);

    initializeScoreFile();

    thread saver(autoSaveThread);

    do {
        clearScreen();
        cout << "Welcome, " << playerName << "!\n";
        cout << "Choose your path:\n\n";
        cout << "[1] Start New Game\n";
        cout << "[2] Level Select\n";
        cout << "[3] Instructions\n";
        cout << "[4] Credits\n";
        cout << "[5] View Rankings\n";
        cout << "[6] Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                startLevel(1);
                break;

            case 2: {
                int levelChoice;
                clearScreen();
                cout << "========= LEVEL SELECT =========\n";
                cout << "[1] Level 1: Basic\n";
                cout << "[2] Level 2: Intermediate\n";
                cout << "[3] Level 3: Advanced\n";
                cout << "\nEnter level number: ";
                cin >> levelChoice;
                cin.ignore();

                startLevel(levelChoice);
                break;
            }

            case 3: showInstructions(); break;
            case 4: showCredits(); break;
            case 5: showRanking(playerName); break;

            case 6:
                cout << "\nGoodbye, " << playerName << "! See you in the maze...\n";
                exitGame = true;
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
                cin.get();
        }

    } while (choice != 6);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    if (saver.joinable()) saver.join();

    return 0;
}
