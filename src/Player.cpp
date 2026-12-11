#include "Player.h"
#include "GameExceptions.h"
#include <utility>

namespace TicTacToe {

Player::Player(std::string name, char symbol)
    : name_(std::move(name)), symbol_(symbol) {
    if (symbol_ != 'X' && symbol_ != 'O') {
        throw InvalidConfigurationException("Player symbol must be 'X' or 'O'.");
    }
    if (name_.empty()) {
        name_ = std::string("Player ") + symbol_;
    }
}

const std::string& Player::getName() const {
    return name_;
}

char Player::getSymbol() const {
    return symbol_;
}

char Player::getOpponentSymbol() const {
    return (symbol_ == 'X') ? 'O' : 'X';
}

} // namespace TicTacToe
