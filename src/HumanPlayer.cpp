#include "HumanPlayer.h"
#include "ConsoleUI.h"
#include <iostream>

namespace TicTacToe {

HumanPlayer::HumanPlayer(const std::string& name, char symbol)
    : Player(name, symbol) {}

int HumanPlayer::chooseMove(const Board& board) {
    while (true) {
        std::string color = (symbol_ == 'X') ? ConsoleUI::BLUE : ConsoleUI::RED;
        std::string prompt = color + ConsoleUI::BOLD + name_ + " (" + symbol_ + ")"
                           + ConsoleUI::RESET + " - Enter cell number (1-9): ";
        int move = ConsoleUI::readIntInRange(prompt, 1, Board::TOTAL_CELLS);
        if (board.isValidMove(move)) {
            return move;
        }
        ConsoleUI::printError("Cell " + std::to_string(move) + " is already taken. Choose an empty cell.");
    }
}

std::string HumanPlayer::getTypeDescription() const {
    return "Human";
}

} // namespace TicTacToe
