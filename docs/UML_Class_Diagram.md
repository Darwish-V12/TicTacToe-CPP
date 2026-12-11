# UML Class Diagram — Tic-Tac-Toe (X-O) [Desktop GUI + Console]

```mermaid
classDiagram
    class Board {
        -char grid_[3][3]
        +placeMark(cellNumber, mark) void
        +clearCell(cellNumber) void
        +reset() void
        +isValidMove(cellNumber) bool
        +getAvailableMoves() vector~int~
        +checkWin(mark) bool
        +getWinner() char
        +getWinningLine() array~int,3~
        +isDraw() bool
        +isGameOver() bool
        +display() void
    }

    class Player {
        <<abstract>>
        #string name_
        #char symbol_
        +chooseMove(board)* int
        +getTypeDescription()* string
        +getName() string
        +getSymbol() char
        +getOpponentSymbol() char
    }

    class HumanPlayer {
        +chooseMove(board) int
        +getTypeDescription() string
    }

    class ComputerPlayer {
        -unique_ptr~Strategy~ strategy_
        +chooseMove(board) int
        +setStrategy(strategy) void
        +getDifficultyName() string
    }

    class Strategy {
        <<interface>>
        +selectMove(board, aiSymbol, opponentSymbol)* int
        +getName()* string
    }

    class RandomStrategy {
        -mt19937 rng_
        +selectMove(board, aiSymbol, opponentSymbol) int
        +getName() string
    }

    class MediumStrategy {
        -mt19937 rng_
        -findWinningMove(board, symbol) int
        +selectMove(board, aiSymbol, opponentSymbol) int
        +getName() string
    }

    class MinimaxStrategy {
        -minimax(board, depth, isMax, alpha, beta) int
        +selectMove(board, aiSymbol, opponentSymbol) int
        +getName() string
    }

    class Game {
        -Board board_
        -unique_ptr~Player~ players_[2]
        -int player1Wins_
        -int player2Wins_
        -int draws_
        +playRound() void
        +runSession() void
        +resetScores() void
        +displayScoreboard() void
    }

    class TicTacToeGUI {
        <<Win32 + GDI+>>
        -Board board_
        -unique_ptr~Strategy~ aiStrategy_
        -bool darkMode_
        -array~int,3~ winningLine_
        +run() int
        -handleCellClick(cell) void
        -executeComputerMove() void
        -render(g) void
    }

    class ConsoleUI {
        <<utility>>
        +enableColors()$ void
        +printHeader(title)$ void
        +printError(msg)$ void
        +readIntInRange(prompt, min, max)$ int
    }

    class GameException
    class InvalidMoveException
    class InvalidConfigurationException
    class InputStreamClosedException

    Player <|-- HumanPlayer
    Player <|-- ComputerPlayer
    Strategy <|.. RandomStrategy
    Strategy <|.. MediumStrategy
    Strategy <|.. MinimaxStrategy
    ComputerPlayer o--> Strategy : uses
    Game *--> Board : owns
    Game *--> Player : manages 2
    TicTacToeGUI *--> Board : owns
    TicTacToeGUI o--> Strategy : delegates AI
    Game ..> ConsoleUI : uses
    Board ..> ConsoleUI : colors
    HumanPlayer ..> ConsoleUI : input
    GameException <|-- InvalidMoveException
    GameException <|-- InvalidConfigurationException
    GameException <|-- InputStreamClosedException
```
