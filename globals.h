#ifndef GLOBALS_H
#define GLOBALS_H

#include <string>
#include <mutex>

// -------- Game State Flags --------
extern bool exitGame;
extern bool timerRunning;

// -------- Player Identity --------
extern std::string playerName;

// -------- Inventory / Stats --------
extern int lifeLevel1;
extern int lifeLevel2;
extern int torchLevel;
extern int keyLevel;
extern int hammerLevel;

// -------- Thread Safety --------
extern std::mutex renderMutex;
extern std::mutex fileMutex;

void clearScreen();

// -------- Shared Functions --------
void recordScore(int level, int moves, int life, int torch, int hammer, int key, bool treasureFound, int totalSeconds);
void loadPreviousStats(const std::string &playerName);
void moveCursorTo(int x, int y);

#endif // GLOBALS_H
