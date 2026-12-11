#include "MediumStrategy.h"
#include "GameExceptions.h"

namespace TicTacToe {

MediumStrategy::MediumStrategy() : rng_(std::random_device{}()) {}

MediumStrategy::MediumStrategy(unsigned int seed) : rng_(seed) {}

int MediumStrategy::findWinningMove(const Board& board, char symbol) const {
    Board simulation = board;
    for (int cell : board.getAvailableMoves()) {
        simulation.placeMark(cell, symbol);
        bool wins = simulation.checkWin(symbol);
        simulation.clearCell(cell);
        if (wins) {
            return cell;
        }
    }
    return -1;
}

int MediumStrategy::selectMove(const Board& board, char aiSymbol, char opponentSymbol) {
    std::vector<int> available = board.getAvailableMoves();
    if (available.empty()) {
        throw InvalidMoveException("No available moves left on the board.");
    }

    // 1. Win immediately if possible
    int winningMove = findWinningMove(board, aiSymbol);
    if (winningMove != -1) {
        return winningMove;
    }

    // 2. Block opponent's immediate win
    int blockingMove = findWinningMove(board, opponentSymbol);
    if (blockingMove != -1) {
        return blockingMove;
    }

    // 3. Prefer center cell if available
    if (board.isCellEmpty(5)) {
        return 5;
    }

    // 4. Otherwise pick a random available cell
    std::uniform_int_distribution<size_t> dist(0, available.size() - 1);
    return available[dist(rng_)];
}

std::string MediumStrategy::getName() const {
    return "Medium (Tactical)";
}

} // namespace TicTacToe
