#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"
#include <memory>

namespace TicTacToe {

/**
 * @brief Coordinates the Tic-Tac-Toe game loop, turns, and multi-round scoreboard.
 *
 * Demonstrates Polymorphism: holds two std::unique_ptr<Player> objects and
 * interacts with them uniformly through the Player abstract interface.
 */
class Game {
public:
    Game(std::unique_ptr<Player> player1, std::unique_ptr<Player> player2, int startingPlayerIndex = 0);

    /**
     * @brief Plays a single round until a player wins or the board is a draw.
     */
    void playRound();

    /**
     * @brief Runs a multi-round session with options to play again or reset scores.
     */
    void runSession();

    /**
     * @brief Resets all scoreboard counters to zero.
     */
    void resetScores();

    void displayScoreboard() const;

    int getPlayer1Wins() const { return player1Wins_; }
    int getPlayer2Wins() const { return player2Wins_; }
    int getDraws() const { return draws_; }

private:
    Board board_;
    std::unique_ptr<Player> players_[2];
    int startingPlayerIndex_;
    int player1Wins_;
    int player2Wins_;
    int draws_;
};

} // namespace TicTacToe

#endif // GAME_H
