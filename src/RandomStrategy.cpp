#include "RandomStrategy.h"
#include "GameExceptions.h"

namespace TicTacToe {

RandomStrategy::RandomStrategy() : rng_(std::random_device{}()) {}

RandomStrategy::RandomStrategy(unsigned int seed) : rng_(seed) {}

int RandomStrategy::selectMove(const Board& board, char /*aiSymbol*/, char /*opponentSymbol*/) {
    std::vector<int> available = board.getAvailableMoves();
    if (available.empty()) {
        throw InvalidMoveException("No available moves left on the board.");
    }
    std::uniform_int_distribution<size_t> dist(0, available.size() - 1);
    return available[dist(rng_)];
}

std::string RandomStrategy::getName() const {
    return "Easy (Random)";
}

} // namespace TicTacToe
