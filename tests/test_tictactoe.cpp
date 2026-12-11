#include "Board.h"
#include "ComputerPlayer.h"
#include "ConsoleUI.h"
#include "Game.h"
#include "GameExceptions.h"
#include "HumanPlayer.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"
#include "RandomStrategy.h"
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace TicTacToe;

namespace {

int testsPassed = 0;
int checksFailed = 0;

/**
 * @brief Release-safe assertion helper (unlike <cassert>, never compiled out by -DNDEBUG).
 */
void check(bool condition, const std::string& expr, const char* file, int line) {
    if (!condition) {
        ++checksFailed;
        std::cerr << "  [FAIL] " << file << ":" << line << " -> Check failed: " << expr << "\n";
    }
}

#define CHECK(cond) check((cond), #cond, __FILE__, __LINE__)

void reportSuite(const std::string& name, int failuresBefore) {
    if (checksFailed == failuresBefore) {
        ++testsPassed;
        std::cout << "  [PASS] " << name << "\n";
    } else {
        std::cout << "  [FAIL] " << name << "\n";
    }
}

// RAII guard to temporarily redirect std::cin and std::cout for deterministic I/O tests
class IORedirectGuard {
public:
    explicit IORedirectGuard(const std::string& fakeInput)
        : inStream_(fakeInput),
          origCin_(std::cin.rdbuf(inStream_.rdbuf())),
          origCout_(std::cout.rdbuf(outStream_.rdbuf())) {}

    ~IORedirectGuard() {
        std::cin.rdbuf(origCin_);
        std::cout.rdbuf(origCout_);
    }

    std::string output() const { return outStream_.str(); }

private:
    std::istringstream inStream_;
    std::ostringstream outStream_;
    std::streambuf* origCin_;
    std::streambuf* origCout_;
};

void testAllWinConditions() {
    int before = checksFailed;
    const std::vector<std::vector<int>> winLines = {
        {1, 2, 3}, {4, 5, 6}, {7, 8, 9}, // Rows
        {1, 4, 7}, {2, 5, 8}, {3, 6, 9}, // Columns
        {1, 5, 9}, {3, 5, 7}             // Diagonals
    };

    for (char mark : {'X', 'O'}) {
        for (const auto& line : winLines) {
            Board b;
            for (int cell : line) {
                b.placeMark(cell, mark);
            }
            CHECK(b.checkWin(mark));
            CHECK(b.getWinner() == mark);
            auto winLine = b.getWinningLine();
            CHECK(winLine[0] == line[0] && winLine[1] == line[1] && winLine[2] == line[2]);
            CHECK(!b.isDraw());
            CHECK(b.isGameOver());
        }
    }
    reportSuite("All 8 win conditions for both X and O (16 cases)", before);
}

void testDrawCondition() {
    int before = checksFailed;
    // X O X
    // X O O
    // O X X
    Board b;
    b.placeMark(1, 'X'); b.placeMark(2, 'O'); b.placeMark(3, 'X');
    b.placeMark(4, 'X'); b.placeMark(5, 'O'); b.placeMark(6, 'O');
    b.placeMark(7, 'O'); b.placeMark(8, 'X'); b.placeMark(9, 'X');

    CHECK(!b.checkWin('X'));
    CHECK(!b.checkWin('O'));
    CHECK(b.getWinner() == Board::EMPTY);
    auto noLine = b.getWinningLine();
    CHECK(noLine[0] == 0 && noLine[1] == 0 && noLine[2] == 0);
    CHECK(b.isFull());
    CHECK(b.isDraw());
    CHECK(b.isGameOver());
    reportSuite("Draw detection on full board with no winner", before);
}

void testInvalidMoveExceptions() {
    int before = checksFailed;
    Board b;
    b.placeMark(5, 'X');

    bool caughtOccupied = false;
    try { b.placeMark(5, 'O'); } catch (const InvalidMoveException&) { caughtOccupied = true; }
    CHECK(caughtOccupied);

    bool caughtZero = false;
    try { b.placeMark(0, 'O'); } catch (const InvalidMoveException&) { caughtZero = true; }
    CHECK(caughtZero);

    bool caughtTen = false;
    try { b.placeMark(10, 'O'); } catch (const InvalidMoveException&) { caughtTen = true; }
    CHECK(caughtTen);

    bool caughtBadMark = false;
    try { b.placeMark(1, 'Z'); } catch (const InvalidMoveException&) { caughtBadMark = true; }
    CHECK(caughtBadMark);

    reportSuite("Exception handling for occupied cell, cell 0, cell 10, and invalid mark", before);
}

void testRandomStrategy() {
    int before = checksFailed;
    Board b;
    b.placeMark(1, 'X');
    b.placeMark(5, 'O');
    RandomStrategy strategy(42);
    int move = strategy.selectMove(b, 'X', 'O');
    CHECK(b.isValidMove(move));
    reportSuite("RandomStrategy picks a valid available cell", before);
}

void testMediumStrategyWinAndBlock() {
    int before = checksFailed;
    MediumStrategy medium(42);

    // Case 1: AI ('O') can win immediately at cell 3
    Board winBoard;
    winBoard.placeMark(1, 'O');
    winBoard.placeMark(2, 'O');
    winBoard.placeMark(4, 'X');
    winBoard.placeMark(5, 'X');
    CHECK(medium.selectMove(winBoard, 'O', 'X') == 3);

    // Case 2: Human ('X') threatens to win at cell 9; AI ('O') must block
    Board blockBoard;
    blockBoard.placeMark(1, 'X');
    blockBoard.placeMark(5, 'X');
    blockBoard.placeMark(2, 'O');
    CHECK(medium.selectMove(blockBoard, 'O', 'X') == 9);

    reportSuite("MediumStrategy takes winning moves and blocks opponent threats", before);
}

void verifyMinimaxNeverLoses(Board board, bool aiTurn, char aiSym, char humanSym, MinimaxStrategy& ai) {
    if (board.isGameOver()) {
        CHECK(!board.checkWin(humanSym));
        return;
    }
    if (aiTurn) {
        int move = ai.selectMove(board, aiSym, humanSym);
        board.placeMark(move, aiSym);
        verifyMinimaxNeverLoses(board, false, aiSym, humanSym, ai);
    } else {
        for (int cell : board.getAvailableMoves()) {
            Board next = board;
            next.placeMark(cell, humanSym);
            verifyMinimaxNeverLoses(next, true, aiSym, humanSym, ai);
        }
    }
}

void testMinimaxUnbeatable() {
    int before = checksFailed;
    MinimaxStrategy minimax;

    verifyMinimaxNeverLoses(Board(), false, 'O', 'X', minimax);
    verifyMinimaxNeverLoses(Board(), true, 'X', 'O', minimax);

    reportSuite("MinimaxStrategy exhaustive proof: 0 losses across ALL possible games (1st & 2nd)", before);
}

void testPolymorphismAndRuntimeStrategySwap() {
    int before = checksFailed;
    std::unique_ptr<ComputerPlayer> ai =
        std::make_unique<ComputerPlayer>("Bot", 'O', std::make_unique<RandomStrategy>(7));
    CHECK(ai->getDifficultyName() == "Easy (Random)");

    ai->setStrategy(std::make_unique<MinimaxStrategy>());
    CHECK(ai->getDifficultyName() == "Hard (Minimax - Unbeatable)");

    Player* basePtr = ai.get();
    Board b;
    b.placeMark(1, 'X');
    int chosen = 0;
    {
        IORedirectGuard io("");
        chosen = basePtr->chooseMove(b);
    }
    CHECK(b.isValidMove(chosen));
    reportSuite("Polymorphism via Player base pointer & runtime Strategy swap", before);
}

void testConsoleUIValidationAndEOF() {
    int before = checksFailed;

    // Rejects invalid inputs ("abc", "0", "3.5", "5 5", "10") then accepts "7"
    {
        IORedirectGuard io("abc\n0\n3.5\n5 5\n10\n7\n");
        int val = ConsoleUI::readIntInRange("Enter: ", 1, 9);
        CHECK(val == 7);
    }

    // Throws InputStreamClosedException on EOF instead of looping infinitely
    bool caughtEOF = false;
    {
        IORedirectGuard io("");
        try {
            ConsoleUI::readIntInRange("", 1, 9);
        } catch (const InputStreamClosedException&) {
            caughtEOF = true;
        }
    }
    CHECK(caughtEOF);

    reportSuite("ConsoleUI rejects bad inputs (abc/0/3.5/5 5/10) & handles EOF gracefully", before);
}

void testHumanPlayerAndGameLoop() {
    int before = checksFailed;

    // HumanPlayer rejects occupied cell (5) and accepts valid cell (3)
    {
        Board b;
        b.placeMark(5, 'X');
        HumanPlayer human("Mostafa", 'O');
        IORedirectGuard io("5\n3\n");
        int move = human.chooseMove(b);
        CHECK(move == 3);
        CHECK(human.getTypeDescription() == "Human");
    }

    // Full Game loop: Player 1 chooses 'O' (must render RED in scoreboard) and wins, then resetScores()
    {
        auto p1 = std::make_unique<HumanPlayer>("Mostafa", 'O');
        auto p2 = std::make_unique<HumanPlayer>("Abdallah", 'X');
        Game game(std::move(p1), std::move(p2), 0);

        // O plays 1, X plays 4, O plays 2, X plays 5, O plays 3 -> O wins top row
        IORedirectGuard io("1\n4\n2\n5\n3\n");
        game.playRound();

        CHECK(game.getPlayer1Wins() == 1);
        CHECK(game.getPlayer2Wins() == 0);
        CHECK(game.getDraws() == 0);

        // Verify Player 1 ('O') is colored RED and Player 2 ('X') is colored BLUE in scoreboard
        std::string out = io.output();
        CHECK(out.find(ConsoleUI::RED + "Mostafa (O)") != std::string::npos);
        CHECK(out.find(ConsoleUI::BLUE + "Abdallah (X)") != std::string::npos);

        game.resetScores();
        CHECK(game.getPlayer1Wins() == 0);
        CHECK(game.getPlayer2Wins() == 0);
        CHECK(game.getDraws() == 0);
    }

    // Full Game draw round
    {
        auto p1 = std::make_unique<HumanPlayer>("P1", 'X');
        auto p2 = std::make_unique<HumanPlayer>("P2", 'O');
        Game game(std::move(p1), std::move(p2), 0);
        // X:1, O:2, X:3, O:5, X:4, O:6, X:8, O:7, X:9 -> Draw
        IORedirectGuard io("1\n2\n3\n5\n4\n6\n8\n7\n9\n");
        game.playRound();
        CHECK(game.getDraws() == 1);
    }

    // Game rejects duplicate symbols
    bool caughtSameSymbol = false;
    try {
        Game badGame(std::make_unique<HumanPlayer>("A", 'X'),
                     std::make_unique<HumanPlayer>("B", 'X'));
    } catch (const InvalidConfigurationException&) {
        caughtSameSymbol = true;
    }
    CHECK(caughtSameSymbol);

    reportSuite("HumanPlayer, Game loop (win, draw, resetScores, symbol-matched scoreboard colors)", before);
}

} // namespace

int main() {
    std::cout << "=================================================================\n";
    std::cout << "   Running Tic-Tac-Toe Automated Unit Tests (Release-Safe)       \n";
    std::cout << "=================================================================\n";

    testAllWinConditions();
    testDrawCondition();
    testInvalidMoveExceptions();
    testRandomStrategy();
    testMediumStrategyWinAndBlock();
    testMinimaxUnbeatable();
    testPolymorphismAndRuntimeStrategySwap();
    testConsoleUIValidationAndEOF();
    testHumanPlayerAndGameLoop();

    std::cout << "=================================================================\n";
    if (checksFailed == 0) {
        std::cout << "   ALL " << testsPassed << " TEST SUITES PASSED SUCCESSFULLY!\n";
        std::cout << "=================================================================\n";
        return 0;
    } else {
        std::cerr << "   TESTS FAILED! (" << checksFailed << " failed check(s))\n";
        std::cout << "=================================================================\n";
        return 1;
    }
}
