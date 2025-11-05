# LOST MAZE: THE CINEMATIC QUEST

A retro-terminal puzzle adventure built in C++. Navigate fog, smash walls, unlock gates, and reach the treasure — all while managing your inventory and surviving the maze.

---

## 🎮 Game Overview

- **Genre**: Puzzle Adventure  
- **Platform**: Windows Console (C++)  
- **Style**: ASCII UI, cinematic logic, strategic progression  
- **Levels**: 3 (Basic, Intermediate, Advanced)

---

## 📁 File Structure & Flow

### 🔄 Flow Summary

- `dashboard.cpp` is the central hub — launches levels, shows instructions, credits, and leaderboard.
- Each `levelX.cpp` uses shared variables from `globals.h` and `globals.cpp`.
- Scores are recorded in `score_<player>.csv` and `highscore.csv`.
- Inventory is saved in `save_<player>.txt`.
- Background thread logs activity in `autosave.log`.

  LostMaze/
├── level1.cpp          # Level 1 logic — basic fog, boosters, treasure
├── level2.cpp          # Level 2 logic — life-based wall breaking, boosters, gate
├── level3.cpp          # Level 3 logic — hammer walls, fog, gate unlock, leaderboard
├── dashboard.cpp       # Main menu, instructions, credits, leaderboard display
├── globals.h           # Shared extern declarations (life, torch, hammer, key, flags)
├── globals.cpp         # Global variable definitions and shared functions
├── maze1.txt           # ASCII layout for Level 1
├── maze2.txt           # ASCII layout for Level 2
├── maze3.txt           # ASCII layout for Level 3
├── score_<player>.csv  # Personal score log per level
├── highscore.csv       # Global leaderboard (auto-generated)
├── save_<player>.txt   # Inventory autosave after each level
├── autosave.log        # Background thread log (every 10 seconds)
└── README.md           # Project overview and documentation

---

## 🧩 Gameplay Mechanics

- **Walls (`|` / `-`)**: Breakable only via life (Level 2)
- **Breakable Walls (`)`)**: Hammer required (Level 3)
- **Fog (`o`)**: Torch required
- **Gates (`G`)**: Unlock with key, clears surrounding `G` and `X`
- **Blocked Paths (`X`)**: Impassable until gate unlock
- **Boosters (`*`)**: +1 life (max 3)
- **Mystery Box (`M`)**: +2 hammers
- **Treasure (`T`)**: Ends the level, records score

---

## 🏆 Leaderboard Logic

- Best score per player per level (lowest moves, fastest time)
- Top 3 shown globally
- Player's rank displayed if outside top 3

---

## 🧠 How to Compile & Run

1. Compile with C++11 or higher:
   ```bash
   g++ dashboard.cpp level1.cpp level2.cpp level3.cpp globals.cpp -o LostMaze -std=c++11
Run the Game:
  ./LostMaze
👤 Developer Profile
Name: Akanksha Singh Alias: Black (Creative Identity) Degree: B.Tech in Computer Science & Engineering (Data Science) University: Dr. A.P.J. Abdul Kalam Technical University, Lucknow Role: Project Head, Lead Developer, Game Designer, Documentation Architect

👥 Credits
Project Head & Lead Developer: Akanksha Singh 
Maze Mechanics: Cinematic Puzzle Engine
ASCII UI Style: Retro Terminal
Level Architecture: Akanksha Singh
HUD & Dashboard: Akanksha Singh
Leaderboard Logic: Akanksha Singh
Documentation & Polish: Akanksha Singh
Special Thanks: Copilot 

📌 Notes

No emojis used — pure terminal aesthetic
Auto-save runs in background every 10 seconds
Inventory saved on level completion
Game Over triggers on life loss or move overflow

🔗 License
This project is for academic and creative showcase. Feel free to fork, remix, or contribute — but always credit the original creator: Akanksha Singh.

## 🧑‍💻 Author

* **Akanksha Singh** - https://www.linkedin.com/in/akanksha-singh-4715a0351/

