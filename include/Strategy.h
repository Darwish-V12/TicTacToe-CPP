#ifndef STRATEGY_H
#define STRATEGY_H

#include "Board.h"
#include <string>

namespace TicTacToe {

/**
 * @brief Abstract Strategy interface for computer move selection (Strategy Design Pattern).
 *
 * Demonstrates Abstraction & Polymorphism: ComputerPlayer interacts solely
 * with this interface, allowing difficulty levels to be swapped dynamically.
 */
class Strategy {
public:
    virtual ~Strategy() = default;

    /**
     * @brief Chooses the next 1-based cell move (1..9) for the AI player.
     * @param board Current board state.
     * @param aiSymbol Symbol played by the computer ('X' or 'O').
     * @param opponentSymbol Symbol played by the opponent ('O' or 'X').
     * @return Selected 1-based cell number.
     */
    virtual int selectMove(const Board& board, char aiSymbol, char opponentSymbol) = 0;

    /**
     * @brief Returns the human-readable difficulty name.
     */
    virtual std::string getName() const = 0;
};

} // namespace TicTacToe

#endif // STRATEGY_H
