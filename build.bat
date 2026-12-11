@echo off
echo ======================================================
echo   Building Tic-Tac-Toe (X-O) — GUI + Console + Tests  
echo ======================================================
echo [1/3] Compiling Native Windows GUI (tictactoe_gui.exe)...
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src\ConsoleUI.cpp src\Board.cpp src\RandomStrategy.cpp src\MediumStrategy.cpp src\MinimaxStrategy.cpp src\TicTacToeGUI.cpp src\main_gui.cpp -o tictactoe_gui.exe -lgdiplus -lgdi32 -luser32 -mwindows
if %errorlevel% neq 0 (
    echo [ERROR] GUI build failed! Make sure g++ (MinGW-w64) is in PATH.
    pause
    exit /b %errorlevel%
)
echo [2/3] Compiling Console Edition (tictactoe.exe)...
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src\ConsoleUI.cpp src\Board.cpp src\RandomStrategy.cpp src\MediumStrategy.cpp src\MinimaxStrategy.cpp src\Player.cpp src\HumanPlayer.cpp src\ComputerPlayer.cpp src\Game.cpp src\main.cpp -o tictactoe.exe
if %errorlevel% neq 0 (
    echo [ERROR] Console build failed!
    pause
    exit /b %errorlevel%
)
echo [3/3] Compiling and Running Automated Unit Tests...
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src\ConsoleUI.cpp src\Board.cpp src\RandomStrategy.cpp src\MediumStrategy.cpp src\MinimaxStrategy.cpp src\Player.cpp src\HumanPlayer.cpp src\ComputerPlayer.cpp src\Game.cpp tests\test_tictactoe.cpp -o test_tictactoe.exe
if %errorlevel% equ 0 (
    test_tictactoe.exe
)
echo.
echo Launching Tic-Tac-Toe GUI Window...
start "" tictactoe_gui.exe
pause
