<h1 align="center">❄️ Tic-Tac-Toe (X-O) — Winter Edition</h1>

<p align="center">
  <b>Object-Oriented C++17 game with a native Windows desktop GUI, a styled console edition,<br>and an unbeatable Minimax AI.</b>
</p>

<p align="center">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white">
  <img alt="Platform" src="https://img.shields.io/badge/GUI-Windows%20(Win32%20%2B%20GDI%2B)-0078D6?logo=windows&logoColor=white">
  <img alt="Console" src="https://img.shields.io/badge/Console-Windows%20%7C%20Linux%20%7C%20macOS-555">
  <img alt="Tests" src="https://img.shields.io/badge/unit%20tests-9%2F9%20passing-2ea44f">
  <img alt="Dependencies" src="https://img.shields.io/badge/external%20libraries-0-orange">
</p>

<p align="center">
  <img src="docs/screenshots/hero.png" alt="Tic-Tac-Toe Winter Edition — Winter Night and Icy Frost themes" width="100%">
</p>

<p align="center">
  <a href="#-team">Team</a> •
  <a href="#-screenshots">Screenshots</a> •
  <a href="#-features">Features</a> •
  <a href="#-how-to-play">How to Play</a> •
  <a href="#-oop-principles-demonstrated">OOP</a> •
  <a href="#-uml-class-diagram">UML</a> •
  <a href="#-how-to-build-and-run">Build & Run</a>
</p>

---

## 👥 Team

| # | Name | Role | Worked On |
| :-: | :--- | :--- | :--- |
| 1 | **Mustafa Darwish** | Team Lead | Desktop GUI & Game Engine |
| 2 | Mohamed Hamada | Team Member | Testing, UML & Documentation |
| 3 | Abdullah El-Far | Team Member | Board, Rules & Exceptions |
| 4 | Esraa Masoud | Team Member | Players & Easy/Medium AI |
| 5 | Esraa El-Saeed  | Team Member | Minimax AI (Hard Level) |

---

## 🖼️ Screenshots

<table>
  <tr>
    <th align="center">🌙 Winter Night</th>
    <th align="center">☀️ Icy Frost</th>
  </tr>
  <tr>
    <td align="center"><img src="docs/screenshots/winter-night-start.png" alt="Winter Night — new game against Hard (Minimax)" width="380"><br><sub>New game vs. <b>Hard (Minimax)</b></sub></td>
    <td align="center"><img src="docs/screenshots/icy-frost-draw.png" alt="Icy Frost — a drawn game" width="380"><br><sub>A well-played <b>draw</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/screenshots/winter-night-win.png" alt="Winter Night — glowing winning line" width="380"><br><sub>Glowing <b>winning line</b></sub></td>
    <td align="center"><img src="docs/screenshots/icy-frost-win.png" alt="Icy Frost — vertical winning line" width="380"><br><sub>Vertical <b>win</b> with live scoreboard</sub></td>
  </tr>
</table>

---

## ✨ Features
- **Two Game Modes:** Player vs. Player and Player vs. Computer.
- **Three Computer Difficulty Levels (Strategy Pattern):**
  - **Easy:** Random valid moves (`RandomStrategy`).
  - **Medium:** Tactical AI that takes immediate wins and blocks opponent threats (`MediumStrategy`).
  - **Hard:** Unbeatable AI powered by depth-aware **Minimax with Alpha-Beta Pruning** (`MinimaxStrategy`).
- **Full Match Customization:** Choose player names, pick `X` or `O`, and choose who plays first.
- **Scoreboard & Session Control:** Tracks wins and draws across rounds with options to play a new round or reset scores.
- **Robust Input & Error Handling:** Custom exception hierarchy (`GameException`, `InvalidMoveException`, `InvalidConfigurationException`, `InputStreamClosedException`) plus safe stream validation.
- **Native Windows Desktop GUI — Winter Edition (`tictactoe_gui.exe`):** Anti-aliased Win32 + GDI+ vector window with **Winter Night** (Aurora + Dark Titlebar + Frosted Glass) and **Icy Frost** themes, vector Snowman & snowy pine header, live toggleable snowfall, gentle procedural winter chimes, pop-in mark animations, sweeping glowing winning line + celebration sparkles, and zero external libraries.
- **Styled Cross-Platform Console UI (`tictactoe.exe`):** Color-coded board (`X` in Blue, `O` in Red) working on Windows 10/11, Linux, and macOS.
- **Release-Safe Automated Unit Tests (`test_tictactoe.exe`):** 9 test suites using a custom `CHECK()` helper active in both Debug and Release (`-DNDEBUG`) builds.

---

## 🎮 How to Play

**Desktop GUI**

| Control | Action |
| :--- | :--- |
| **Mouse click** or keys **`1`–`9`** | Place your mark on a tile |
| **`R`** | Start a new round |
| **`T`** | Switch theme (Winter Night ⇄ Icy Frost) |
| **`S`** | Toggle snowfall |
| **`M`** | Mute / unmute sounds |

Use the on-screen buttons to choose the game mode, difficulty, your mark (`X` / `O`), and who plays first.

**Console:** pick a mode and difficulty from the menu, then type a cell number from `1` to `9`.

```text
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

---

## 🧱 OOP Principles Demonstrated
| Principle | Implementation in Project |
| :--- | :--- |
| **Encapsulation** | `Board` keeps `grid_[3][3]` private and only allows state changes via validated methods (`placeMark`, `reset`). |
| **Abstraction** | Abstract base class `Player` (pure virtual `chooseMove()`) and abstract interface `Strategy` (pure virtual `selectMove()`). |
| **Inheritance** | `HumanPlayer` and `ComputerPlayer` inherit from `Player`; `RandomStrategy`, `MediumStrategy`, and `MinimaxStrategy` inherit from `Strategy`. |
| **Polymorphism** | `Game` stores two `std::unique_ptr<Player>` pointers and runs turns polymorphically without knowing whether players are human or AI. |
| **Strategy Design Pattern** | Both `ComputerPlayer` (Console) and `TicTacToeGUI` (Desktop Window) compose a `std::unique_ptr<Strategy>`, allowing dynamic difficulty switching without modifying UI or player code. |
| **Separation of Concerns** | The exact same OOP core (`Board`, `Strategy`, `RandomStrategy`, `MediumStrategy`, `MinimaxStrategy`) powers both the Console UI and the Win32 + GDI+ Desktop GUI. |

---

## 📐 UML Class Diagram

<p align="center">
  <a href="docs/UML_Class_Diagram.png">
    <img src="docs/UML_Class_Diagram.png" alt="UML class diagram of the Tic-Tac-Toe project" width="100%">
  </a>
  <br>
  <sub>Click the image for full resolution. Also available as
  <a href="docs/UML_Class_Diagram.svg">SVG</a>,
  <a href="docs/UML_Class_Diagram.puml">PlantUML</a>, and
  <a href="docs/UML_Class_Diagram.md">Mermaid</a>.</sub>
</p>

---

## 🗂️ Project Structure
```text
TicTacToe_CPP_Project/
├── include/                    # Header files (.h)
│   ├── Board.h
│   ├── ComputerPlayer.h
│   ├── ConsoleUI.h
│   ├── Game.h
│   ├── GameExceptions.h
│   ├── HumanPlayer.h
│   ├── MediumStrategy.h
│   ├── MinimaxStrategy.h
│   ├── Player.h
│   ├── RandomStrategy.h
│   ├── Strategy.h
│   └── TicTacToeGUI.h
├── src/                        # Implementation files (.cpp)
│   ├── Board.cpp
│   ├── ComputerPlayer.cpp
│   ├── ConsoleUI.cpp
│   ├── Game.cpp
│   ├── HumanPlayer.cpp
│   ├── MediumStrategy.cpp
│   ├── MinimaxStrategy.cpp
│   ├── Player.cpp
│   ├── RandomStrategy.cpp
│   ├── TicTacToeGUI.cpp
│   ├── main.cpp
│   └── main_gui.cpp
├── tests/
│   └── test_tictactoe.cpp      # Automated C++ unit test suite
├── docs/
│   ├── screenshots/            # Game screenshots used in this README
│   ├── UML_Class_Diagram.png   # High-resolution UML Class Diagram
│   ├── UML_Class_Diagram.svg   # Vector UML Class Diagram
│   ├── UML_Class_Diagram.puml  # PlantUML source
│   ├── UML_Class_Diagram.md    # Mermaid UML diagram
│   ├── Minimax_Explanation.md  # Detailed Minimax algorithm guide
│   └── Test_Plan.md            # Test cases documentation
├── Makefile
├── CMakeLists.txt
├── build.bat                   # One-click Windows MinGW build script
└── README.md
```

---

## 🚀 How to Build and Run

> **Requirements:** a C++17 compiler (`g++` / MinGW, Clang, or MSVC). The Desktop GUI needs Windows (Win32 + GDI+); the Console edition runs on Windows, Linux, and macOS.

### Option 0: Native Windows Desktop GUI (Recommended — Zero External Libraries!)
Uses built-in Windows **Win32 + GDI+** anti-aliased vector graphics (Winter Night / Icy Frost themes, mouse hover previews, glowing winning line, live scoreboard):
```powershell
# 1) Compile the Desktop GUI Window
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src/ConsoleUI.cpp src/Board.cpp src/RandomStrategy.cpp src/MediumStrategy.cpp src/MinimaxStrategy.cpp src/TicTacToeGUI.cpp src/main_gui.cpp -o tictactoe_gui.exe -lgdiplus -lgdi32 -luser32 -mwindows

# 2) Launch the Window
.\tictactoe_gui.exe
```

### Option 1: Console Edition Using `g++` Directly (Windows MinGW / Linux / macOS)
```bash
# Compile the main application
g++ -std=c++17 -Wall -Wextra -Iinclude src/ConsoleUI.cpp src/Board.cpp src/RandomStrategy.cpp src/MediumStrategy.cpp src/MinimaxStrategy.cpp src/Player.cpp src/HumanPlayer.cpp src/ComputerPlayer.cpp src/Game.cpp src/main.cpp -o tictactoe

# Run the game
./tictactoe        # Linux / macOS
tictactoe.exe      # Windows
```

### Option 2: Using `Makefile`
```bash
make               # Builds ./tictactoe
make run           # Builds and runs the game
make test          # Compiles and runs all automated unit tests
make clean         # Cleans compiled binaries
```

### Option 3: Windows One-Click Build
Double-click `build.bat` (requires `g++` / MinGW in your system `PATH`).

### Option 4: Using CMake (CLion / Visual Studio / VS Code)
```bash
cmake -B build
cmake --build build
./build/tictactoe
ctest --test-dir build --output-on-failure
```

---

## 📚 Documentation
| File | Description |
| :--- | :--- |
| [`docs/UML_Class_Diagram.png`](docs/UML_Class_Diagram.png) | UML class diagram of the whole project |
| [`docs/Minimax_Explanation.md`](docs/Minimax_Explanation.md) | How the unbeatable Minimax + Alpha-Beta AI works |
| [`docs/Test_Plan.md`](docs/Test_Plan.md) | All 15 test cases and their expected results |
