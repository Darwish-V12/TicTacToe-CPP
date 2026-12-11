#ifndef MINIMAX_STRATEGY_H
#define MINIMAX_STRATEGY_H

#include "Strategy.h"

namespace TicTacToe {

/**
 * @brief Hard (Unbeatable) difficulty strategy using the Minimax algorithm
 *        with depth-adjusted scoring and alpha-beta pruning.
 *
 * Depth adjustment guarantees the AI prefers faster wins (10 - depth) and
 * prolongs unavoidable losses (depth - 10), playing optimally in every state.
 */
class MinimaxStrategy final : public Strategy {
public:
    int selectMove(const Board& board, char aiSymbol, char opponentSymbol) override;
    std::string getName() const override;

private:
    int minimax(Board& board, int depth, bool isMaximizing,
                char aiSymbol, char opponentSymbol, int alpha, int beta) const;
};

} // namespace TicTacToe

#endif // MINIMAX_STRATEGY_H
