#ifndef RANDOM_STRATEGY_H
#define RANDOM_STRATEGY_H

#include "Strategy.h"
#include <random>

namespace TicTacToe {

/**
 * @brief Easy difficulty strategy: selects a valid move uniformly at random.
 */
class RandomStrategy final : public Strategy {
public:
    RandomStrategy();
    explicit RandomStrategy(unsigned int seed);

    int selectMove(const Board& board, char aiSymbol, char opponentSymbol) override;
    std::string getName() const override;

private:
    std::mt19937 rng_;
};

} // namespace TicTacToe

#endif // RANDOM_STRATEGY_H
