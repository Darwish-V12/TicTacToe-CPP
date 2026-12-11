#include "Board.h"
#include "ConsoleUI.h"
#include "GameExceptions.h"
#include <iostream>

namespace TicTacToe {

Board::Board() {
    reset();
}

void Board::cellNumberToCoords(int cellNumber, int& row, int& col) {
    if (cellNumber < 1 || cellNumber > TOTAL_CELLS) {
        throw InvalidMoveException("Cell number must be between 1 and 9.");
    }
    row = (cellNumber - 1) / SIZE;
    col = (cellNumber - 1) % SIZE;
}

bool Board::isValidMark(char mark) {
    return mark == 'X' || mark == 'O';
}

void Board::placeMark(int cellNumber, char mark) {
    int row = 0, col = 0;
    cellNumberToCoords(cellNumber, row, col);
    placeMarkAt(row, col, mark);
}

void Board::placeMarkAt(int row, int col, char mark) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        throw InvalidMoveException("Board coordinates are out of range.");
    }
    if (!isValidMark(mark)) {
        throw InvalidMoveException("Mark must be 'X' or 'O'.");
    }
    if (grid_[row][col] != EMPTY) {
        throw InvalidMoveException("Selected cell is already occupied.");
    }
    grid_[row][col] = mark;
}

void Board::clearCell(int cellNumber) {
    int row = 0, col = 0;
    cellNumberToCoords(cellNumber, row, col);
    grid_[row][col] = EMPTY;
}

void Board::reset() {
    for (auto& row : grid_) {
        row.fill(EMPTY);
    }
}

bool Board::isCellEmpty(int cellNumber) const {
    int row = 0, col = 0;
    cellNumberToCoords(cellNumber, row, col);
    return grid_[row][col] == EMPTY;
}

bool Board::isValidMove(int cellNumber) const {
    if (cellNumber < 1 || cellNumber > TOTAL_CELLS) {
        return false;
    }
    return isCellEmpty(cellNumber);
}

char Board::getCell(int row, int col) const {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        throw InvalidMoveException("Board coordinates are out of range.");
    }
    return grid_[row][col];
}

char Board::getCellByNumber(int cellNumber) const {
    int row = 0, col = 0;
    cellNumberToCoords(cellNumber, row, col);
    return grid_[row][col];
}

std::vector<int> Board::getAvailableMoves() const {
    std::vector<int> moves;
    moves.reserve(TOTAL_CELLS);
    for (int cell = 1; cell <= TOTAL_CELLS; ++cell) {
        if (isCellEmpty(cell)) {
            moves.push_back(cell);
        }
    }
    return moves;
}

bool Board::checkWin(char mark) const {
    if (!isValidMark(mark)) {
        return false;
    }

    // Check rows and columns
    for (int i = 0; i < SIZE; ++i) {
        if (grid_[i][0] == mark && grid_[i][1] == mark && grid_[i][2] == mark) {
            return true;
        }
        if (grid_[0][i] == mark && grid_[1][i] == mark && grid_[2][i] == mark) {
            return true;
        }
    }

    // Check main and anti diagonals
    if (grid_[0][0] == mark && grid_[1][1] == mark && grid_[2][2] == mark) {
        return true;
    }
    if (grid_[0][2] == mark && grid_[1][1] == mark && grid_[2][0] == mark) {
        return true;
    }

    return false;
}

char Board::getWinner() const {
    if (checkWin('X')) return 'X';
    if (checkWin('O')) return 'O';
    return EMPTY;
}

std::array<int, 3> Board::getWinningLine() const {
    static constexpr std::array<std::array<int, 3>, 8> LINES = {{
        {1, 2, 3}, {4, 5, 6}, {7, 8, 9}, // Rows
        {1, 4, 7}, {2, 5, 8}, {3, 6, 9}, // Columns
        {1, 5, 9}, {3, 5, 7}             // Diagonals
    }};

    for (const auto& line : LINES) {
        char a = getCellByNumber(line[0]);
        if (a != EMPTY && a == getCellByNumber(line[1]) && a == getCellByNumber(line[2])) {
            return line;
        }
    }
    return {0, 0, 0};
}

bool Board::isFull() const {
    for (const auto& row : grid_) {
        for (char cell : row) {
            if (cell == EMPTY) {
                return false;
            }
        }
    }
    return true;
}

bool Board::isDraw() const {
    return isFull() && getWinner() == EMPTY;
}

bool Board::isGameOver() const {
    return getWinner() != EMPTY || isFull();
}

void Board::display() const {
    std::cout << "\n";
    for (int r = 0; r < SIZE; ++r) {
        std::cout << "          ";
        for (int c = 0; c < SIZE; ++c) {
            int cellNum = r * SIZE + c + 1;
            char val = grid_[r][c];

            if (val == 'X') {
                std::cout << " " << ConsoleUI::BLUE << ConsoleUI::BOLD << "X" << ConsoleUI::RESET << " ";
            } else if (val == 'O') {
                std::cout << " " << ConsoleUI::RED << ConsoleUI::BOLD << "O" << ConsoleUI::RESET << " ";
            } else {
                std::cout << " " << ConsoleUI::DIM << cellNum << ConsoleUI::RESET << " ";
            }

            if (c < SIZE - 1) {
                std::cout << ConsoleUI::WHITE << "|" << ConsoleUI::RESET;
            }
        }
        std::cout << "\n";
        if (r < SIZE - 1) {
            std::cout << "          " << ConsoleUI::WHITE << "---+---+---" << ConsoleUI::RESET << "\n";
        }
    }
    std::cout << "\n";
}

} // namespace TicTacToe
