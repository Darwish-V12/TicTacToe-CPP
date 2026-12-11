#include "MinimaxStrategy.h"
#include "GameExceptions.h"
#include <algorithm>
#include <limits>

namespace TicTacToe {

int MinimaxStrategy::minimax(Board& board, int depth, bool isMaximizing,
                             char aiSymbol, char opponentSymbol,
                             int alpha, int beta) const {
    // Terminal state evaluation with depth preference
    if (board.checkWin(aiSymbol)) {
        return 10 - depth; // Prefer quicker wins
    }
    if (board.checkWin(opponentSymbol)) {
        return depth - 10; // Delay unavoidable losses
    }
    if (board.isFull()) {
        return 0; // Draw
    }

    if (isMaximizing) {
        int bestScore = std::numeric_limits<int>::min();
        for (int cell : board.getAvailableMoves()) {
            board.placeMark(cell, aiSymbol);
            int score = minimax(board, depth + 1, false, aiSymbol, opponentSymbol, alpha, beta);
            board.clearCell(cell);

            bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);
            if (beta <= alpha) {
                break; // Alpha-beta cutoff
            }
        }
        return bestScore;
    } else {
        int bestScore = std::numeric_limits<int>::max();
        for (int cell : board.getAvailableMoves()) {
            board.placeMark(cell, opponentSymbol);
            int score = minimax(board, depth + 1, true, aiSymbol, opponentSymbol, alpha, beta);
            board.clearCell(cell);

            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
            if (beta <= alpha) {
                break; // Alpha-beta cutoff
            }
        }
        return bestScore;
    }
}

int MinimaxStrategy::selectMove(const Board& board, char aiSymbol, char opponentSymbol) {
    std::vector<int> available = board.getAvailableMoves();
    if (available.empty()) {
        throw InvalidMoveException("No available moves left on the board.");
    }

    // Fast optimal opening when board is completely empty (saves search time)
    if (available.size() == Board::TOTAL_CELLS) {
        return 5;
    }

    Board simulation = board;
    int bestMove = available.front();
    int bestScore = std::numeric_limits<int>::min();

    for (int cell : available) {
        simulation.placeMark(cell, aiSymbol);
        int score = minimax(simulation, 0, false, aiSymbol, opponentSymbol,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max());
        simulation.clearCell(cell);

        if (score > bestScore) {
            bestScore = score;
            bestMove = cell;
        }
    }

    return bestMove;
}

std::string MinimaxStrategy::getName() const {
    return "Hard (Minimax - Unbeatable)";
}

} // namespace TicTacToe
