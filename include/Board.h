#ifndef BOARD_H
#define BOARD_H

#include <array>
#include <vector>

namespace TicTacToe {

/**
 * @brief Represents the 3x3 Tic-Tac-Toe board.
 *
 * Demonstrates Encapsulation: the internal grid is private and can only be
 * modified through validated public methods.
 */
class Board {
public:
    static constexpr int SIZE = 3;
    static constexpr int TOTAL_CELLS = 9;
    static constexpr char EMPTY = ' ';

    Board();

    /**
     * @brief Places a mark ('X' or 'O') at 1-based cell index (1..9).
     * @throws InvalidMoveException if index is invalid, cell is occupied, or mark is invalid.
     */
    void placeMark(int cellNumber, char mark);

    /**
     * @brief Places a mark at 0-based (row, col).
     * @throws InvalidMoveException if coordinates are out of range or occupied.
     */
    void placeMarkAt(int row, int col, char mark);

    /**
     * @brief Clears a specific cell (used internally by AI simulation / backtracking).
     */
    void clearCell(int cellNumber);

    /**
     * @brief Resets all cells to EMPTY.
     */
    void reset();

    bool isCellEmpty(int cellNumber) const;
    bool isValidMove(int cellNumber) const;
    char getCell(int row, int col) const;
    char getCellByNumber(int cellNumber) const;

    /**
     * @brief Returns a list of all available 1-based cell numbers (1..9).
     */
    std::vector<int> getAvailableMoves() const;

    /**
     * @brief Checks if the specified mark has formed a winning line.
     */
    bool checkWin(char mark) const;

    /**
     * @brief Returns winning mark ('X' or 'O'), or EMPTY if no winner yet.
     */
    char getWinner() const;

    /**
     * @brief Returns the three 1-based cell numbers forming the winning line,
     *        or {0, 0, 0} if there is no winner yet.
     */
    std::array<int, 3> getWinningLine() const;

    /**
     * @brief Returns true if all 9 cells are filled.
     */
    bool isFull() const;

    /**
     * @brief Returns true if the board is full and neither player won.
     */
    bool isDraw() const;

    /**
     * @brief Returns true if the game has ended (win or draw).
     */
    bool isGameOver() const;

    /**
     * @brief Renders the styled 3x3 board to standard output.
     */
    void display() const;

private:
    std::array<std::array<char, SIZE>, SIZE> grid_;

    static void cellNumberToCoords(int cellNumber, int& row, int& col);
    static bool isValidMark(char mark);
};

} // namespace TicTacToe

#endif // BOARD_H
