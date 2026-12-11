#ifndef PLAYER_H
#define PLAYER_H

#include "Board.h"
#include <string>

namespace TicTacToe {

/**
 * @brief Abstract base class representing a Tic-Tac-Toe player.
 *
 * Demonstrates Abstraction & Inheritance: Game operates purely on Player
 * pointers without distinguishing between HumanPlayer and ComputerPlayer.
 */
class Player {
public:
    Player(std::string name, char symbol);
    virtual ~Player() = default;

    /**
     * @brief Pure virtual method to choose a 1-based cell number (1..9).
     */
    virtual int chooseMove(const Board& board) = 0;

    /**
     * @brief Returns a descriptive player type label (e.g., "Human" or "Computer (Hard)").
     */
    virtual std::string getTypeDescription() const = 0;

    const std::string& getName() const;
    char getSymbol() const;
    char getOpponentSymbol() const;

protected:
    std::string name_;
    char symbol_;
};

} // namespace TicTacToe

#endif // PLAYER_H
