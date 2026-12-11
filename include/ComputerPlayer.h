#ifndef COMPUTER_PLAYER_H
#define COMPUTER_PLAYER_H

#include "Player.h"
#include "Strategy.h"
#include <memory>

namespace TicTacToe {

/**
 * @brief Concrete Player that delegates move selection to a pluggable Strategy.
 *
 * Demonstrates Composition and the Strategy Design Pattern: the AI difficulty
 * can be changed at runtime via setStrategy() without modifying ComputerPlayer.
 */
class ComputerPlayer final : public Player {
public:
    ComputerPlayer(const std::string& name, char symbol, std::unique_ptr<Strategy> strategy);

    int chooseMove(const Board& board) override;
    std::string getTypeDescription() const override;

    void setStrategy(std::unique_ptr<Strategy> strategy);
    std::string getDifficultyName() const;

private:
    std::unique_ptr<Strategy> strategy_;
};

} // namespace TicTacToe

#endif // COMPUTER_PLAYER_H
