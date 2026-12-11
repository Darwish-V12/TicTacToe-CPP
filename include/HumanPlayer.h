#ifndef HUMAN_PLAYER_H
#define HUMAN_PLAYER_H

#include "Player.h"

namespace TicTacToe {

/**
 * @brief Concrete Player that reads and validates moves from the console user.
 */
class HumanPlayer final : public Player {
public:
    HumanPlayer(const std::string& name, char symbol);

    int chooseMove(const Board& board) override;
    std::string getTypeDescription() const override;
};

} // namespace TicTacToe

#endif // HUMAN_PLAYER_H
