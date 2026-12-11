# Tic-Tac-Toe (X-O) Game — Object-Oriented C++17 Project

A modular, clean Object-Oriented C++ implementation of the classic **Tic-Tac-Toe (X-O)** game featuring **Player vs. Player** and **Player vs. Computer** modes with three pluggable AI difficulty levels (including an **unbeatable Minimax AI**).

---

## Team Members

| # | Name | Role |
| :-: | :--- | :--- |
| 1 | **Mostafa Darwish** | Team Lead |
| 2 | Mohamed Hamada | Team Member |
| 3 | Abdullah El-Far | Team Member |
| 4 | Esraa Masoud | Team Member |
| 5 | Esraa El-Sayed | Team Member |

---

## Features
- **Two Game Modes:** Player vs. Player and Player vs. Computer.
- **Three Computer Difficulty Levels (Strategy Pattern):**
  - **Easy:** Random valid moves (`RandomStrategy`).
  - **Medium:** Tactical AI that takes immediate wins and blocks opponent threats (`MediumStrategy`).
  - **Hard:** Unbeatable AI powered by depth-aware **Minimax with Alpha-Beta Pruning** (`MinimaxStrategy`).
- **Full Match Customization:** Choose player names, pick `X` or `O`, and choose who plays first.
- **Scoreboard & Session Control:** Tracks wins and draws across rounds with options to play a new round or reset scores.
- **Robust Input & Error Handling:** Custom exception hierarchy (`GameException`, `InvalidMoveException`, `InvalidConfigurationException`) plus safe stream validation.
- **Native Windows Desktop GUI — Winter Edition (`tictactoe_gui.exe`):** Anti-aliased Win32 + GDI+ vector window with **Winter Night** (Aurora + Dark Titlebar + Frosted Glass) and **Icy Frost** themes, vector Snowman & snowy pine header, live toggleable snowfall (`S`), gentle procedural winter chimes (`M`), pop-in mark animations, sweeping glowing winning line + celebration sparkles, and zero external libraries.
- **Styled Cross-Platform Console UI (`tictactoe.exe`):** Color-coded board (`X` in Blue, `O` in Red) working on Windows 10/11, Linux, and macOS.
- **Release-Safe Automated Unit Tests (`test_tictactoe.exe`):** 9 test suites using a custom `CHECK()` helper active in both Debug and Release (`-DNDEBUG`) builds.

---

## OOP Principles Demonstrated
| Principle | Implementation in Project |
| :--- | :--- |
| **Encapsulation** | `Board` keeps `grid_[3][3]` private and only allows state changes via validated methods (`placeMark`, `reset`). |
| **Abstraction** | Abstract base class `Player` (pure virtual `chooseMove()`) and abstract interface `Strategy` (pure virtual `selectMove()`). |
| **Inheritance** | `HumanPlayer` and `ComputerPlayer` inherit from `Player`; `RandomStrategy`, `MediumStrategy`, and `MinimaxStrategy` inherit from `Strategy`. |
| **Polymorphism** | `Game` stores two `std::unique_ptr<Player>` pointers and runs turns polymorphically without knowing whether players are human or AI. |
| **Strategy Design Pattern** | Both `ComputerPlayer` (Console) and `TicTacToeGUI` (Desktop Window) compose a `std::unique_ptr<Strategy>`, allowing dynamic difficulty switching without modifying UI or player code. |
| **Separation of Concerns** | The exact same OOP core (`Board`, `Strategy`, `RandomStrategy`, `MediumStrategy`, `MinimaxStrategy`) powers both the Console UI and the Win32 + GDI+ Desktop GUI. |

---

## Project Structure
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

## How to Build and Run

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

## Documentation
| File | Description |
| :--- | :--- |
| [`docs/UML_Class_Diagram.png`](docs/UML_Class_Diagram.png) | UML class diagram of the whole project |
| [`docs/Minimax_Explanation.md`](docs/Minimax_Explanation.md) | How the unbeatable Minimax + Alpha-Beta AI works |
| [`docs/Test_Plan.md`](docs/Test_Plan.md) | All 15 test cases and their expected results |

---

## Requirements
- A C++17 compiler (`g++` / MinGW, Clang, or MSVC)
- Windows is required only for the Desktop GUI (Win32 + GDI+); the Console edition runs on Windows, Linux, and macOS.
