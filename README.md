#  Dungeon Escape – C++ Maze Survival Game

**Dungeon Escape** is a console-based maze survival game developed in C++. The player takes the role of Pico, a fearless explorer trapped inside a dangerous dungeon filled with enemies, deadly bombs, and hidden treasures.

The objective is to navigate through three challenging stages, avoid enemies, collect treasures, manage health, and reach the exit to escape the dungeon alive.

Can you survive all three stages?

##  Features

###  Gameplay
- **Maze Navigation:** Explore maze-based environments with walls, paths, obstacles, and exits.
- **Three Stages:** Progress through three different dungeon stages.
- **Enemy Movement:** Face enemies that move randomly throughout the maze.
- **Health System:** Start with 100 health points and avoid dangerous encounters.
- **Score System:** Collect treasures to increase your score.
- **Game Over System:** The game ends when your health reaches zero.
- **Replay Option:** Start a new game after completing or losing a round.

###  Game Mechanics

| Element | Symbol | Effect |
|---|---|---|
| Player | P | Main character controlled by the user |
| Enemy | M | Reduces health by 25 on contact |
| Bomb | B | Reduces health by 25 |
| Treasure | T | Increases score by 10 |
| Exit | E | Completes the current stage |
| Walls | #, -, \| | Blocks player movement |

###  Difficulty Levels

Choose from three difficulty settings before starting the game.

| Difficulty | Enemy Delay | Challenge |
|---|---:|---|
| Easy | 250 ms | Slower enemy movement |
| Medium | 180 ms | Moderate enemy movement |
| Hard | 120 ms | Faster enemy movement |

The lower the enemy delay, the faster enemies move, making survival more challenging.

###  Multiple Stages

The game contains three dungeon stages, each with its own maze layout.

- **Stage 1:** Begin your escape and learn to navigate the dungeon.
- **Stage 2:** Face a new maze arrangement with additional challenges.
- **Stage 3:** Complete the final dungeon and secure your freedom.

##  Controls

| Key | Action |
|---|---|
| W | Move Up |
| A | Move Left |
| S | Move Down |
| D | Move Right |
| ↑ | Move Up |
| ↓ | Move Down |
| ← | Move Left |
| → | Move Right |
| Q | Quit Current Game |

## 🛠️ Technologies & Concepts Used

| Technology / Concept | Purpose |
|---|---|
| C++ | Core programming language |
| 2D Character Arrays | Represent maze layouts |
| 1D Arrays | Store enemy coordinates |
| Functions | Organize gameplay operations |
| Pointers | Manage access to different stage maps |
| Random Number Generation | Control random enemy movement |
| Loops | Handle continuous gameplay |
| Conditional Statements | Implement game rules and decisions |
| Windows API | Control console cursor positioning |
| `<conio.h>` | Detect keyboard input without waiting for Enter |
| `<windows.h>` | Handle console operations and timing |
| `<ctime>` | Initialize random number generation |

##  Project Structure

```text
Dungeon-Escape/
│
├── main.cpp
│
└── README.md
```

## ⚙️ How to Run

### 1. Clone the Repository

```bash
git clone https://github.com/your-username/Dungeon-Escape.git
```

### 2. Open the Project

Open the project folder in Visual Studio or VS Code.

### 3. Compile the Program

Using MinGW (g++):

```bash
g++ main.cpp -o DungeonEscape
```

### 4. Run the Game

```bash
DungeonEscape.exe
```

**Requirements:**
- C++ compiler (MinGW / GCC or Visual Studio).
- Windows operating system.
- Terminal or console that supports Windows console functions.

##  Core Game Logic

The project is divided into several functions responsible for different game operations:

| Function | Responsibility |
|---|---|
| `main()` | Controls the main game flow |
| `resetGame()` | Resets health, score, stage, and game state |
| `loadStage()` | Loads the selected maze layout |
| `printMaze()` | Displays the current maze |
| `movePlayer()` | Handles player movement and interactions |
| `moveEnemies()` | Controls random enemy movement |
| `setCursorPosition()` | Updates console cursor position |
| `clearScreen()` | Clears the console |
| `loadingScreen()` | Displays loading animation |
| `checkint()` | Validates difficulty selection input |

##  Learning Objectives

This project helped strengthen practical understanding of:

- C++ programming fundamentals.
- Two-dimensional arrays and maze representation.
- Functions and modular programming.
- Pointers and array manipulation.
- Random number generation.
- Real-time keyboard input.
- Basic game development logic.
- Collision detection and movement restrictions.
- Health and score management.
- Windows console programming.

##  Future Improvements

- Add more dungeon stages and maze designs.
- Introduce different enemy types and movement patterns.
- Add a leaderboard and high-score saving system.
- Implement collectible power-ups and health packs.
- Introduce additional traps and obstacles.
- Add sound effects and background music.
- Implement a graphical user interface.

##  Author

**Muhammad Umair Azhar**

Computer Science Student | C++ Programmer

---

⭐ If you enjoyed this project, consider giving the repository a star!
