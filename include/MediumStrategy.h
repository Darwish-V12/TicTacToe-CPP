#ifndef MEDIUM_STRATEGY_H
#define MEDIUM_STRATEGY_H

#include "Strategy.h"
#include <random>

namespace TicTacToe {

/**
 * @brief Medium difficulty strategy:
 *   1. Take an immediate winning move if available.
 *   2. Block an opponent's immediate winning move if threatened.
 *   3. Otherwise, take center (5) if free, or pick a random available cell.
 */
class MediumStrategy final : public Strategy {
public:
    MediumStrategy();
    explicit MediumStrategy(unsigned int seed);

    int selectMove(const Board& board, char aiSymbol, char opponentSymbol) override;
    std::string getName() const override;

private:
    std::mt19937 rng_;

    int findWinningMove(const Board& board, char symbol) const;
};

} // namespace TicTacToe

#endif // MEDIUM_STRATEGY_H
