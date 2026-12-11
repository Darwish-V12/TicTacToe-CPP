#include "ComputerPlayer.h"
#include "ConsoleUI.h"
#include "GameExceptions.h"
#include <iostream>

namespace TicTacToe {

ComputerPlayer::ComputerPlayer(const std::string& name, char symbol,
                               std::unique_ptr<Strategy> strategy)
    : Player(name, symbol), strategy_(std::move(strategy)) {
    if (!strategy_) {
        throw InvalidConfigurationException("ComputerPlayer requires a valid Strategy.");
    }
}

int ComputerPlayer::chooseMove(const Board& board) {
    int move = strategy_->selectMove(board, symbol_, getOpponentSymbol());
    std::string color = (symbol_ == 'X') ? ConsoleUI::BLUE : ConsoleUI::RED;
    std::cout << color << ConsoleUI::BOLD << name_ << " (" << symbol_ << ")"
              << ConsoleUI::RESET << " [" << strategy_->getName()
              << "] chooses cell " << ConsoleUI::BOLD << move << ConsoleUI::RESET << ".\n";
    return move;
}

std::string ComputerPlayer::getTypeDescription() const {
    return "Computer - " + strategy_->getName();
}

void ComputerPlayer::setStrategy(std::unique_ptr<Strategy> strategy) {
    if (!strategy) {
        throw InvalidConfigurationException("Strategy cannot be null.");
    }
    strategy_ = std::move(strategy);
}

std::string ComputerPlayer::getDifficultyName() const {
    return strategy_->getName();
}

} // namespace TicTacToe
