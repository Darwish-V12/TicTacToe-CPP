#include "Game.h"
#include "ConsoleUI.h"
#include "GameExceptions.h"
#include <iostream>

namespace TicTacToe {

Game::Game(std::unique_ptr<Player> player1, std::unique_ptr<Player> player2, int startingPlayerIndex)
    : startingPlayerIndex_(startingPlayerIndex == 1 ? 1 : 0),
      player1Wins_(0),
      player2Wins_(0),
      draws_(0) {
    if (!player1 || !player2) {
        throw InvalidConfigurationException("Game requires two valid players.");
    }
    if (player1->getSymbol() == player2->getSymbol()) {
        throw InvalidConfigurationException("Players must have different symbols ('X' and 'O').");
    }
    players_[0] = std::move(player1);
    players_[1] = std::move(player2);
}

void Game::displayScoreboard() const {
    const std::string& p1Color = (players_[0]->getSymbol() == 'X') ? ConsoleUI::BLUE : ConsoleUI::RED;
    const std::string& p2Color = (players_[1]->getSymbol() == 'X') ? ConsoleUI::BLUE : ConsoleUI::RED;

    ConsoleUI::printDivider();
    std::cout << ConsoleUI::BOLD << "  SCOREBOARD  |  "
              << p1Color << players_[0]->getName() << " (" << players_[0]->getSymbol() << "): " << player1Wins_
              << ConsoleUI::RESET << "  |  "
              << p2Color << players_[1]->getName() << " (" << players_[1]->getSymbol() << "): " << player2Wins_
              << ConsoleUI::RESET << "  |  "
              << ConsoleUI::YELLOW << "Draws: " << draws_
              << ConsoleUI::RESET << "\n";
    ConsoleUI::printDivider();
}

void Game::resetScores() {
    player1Wins_ = 0;
    player2Wins_ = 0;
    draws_ = 0;
}

void Game::playRound() {
    board_.reset();
    int currentIdx = startingPlayerIndex_;

    ConsoleUI::printHeader("TIC-TAC-TOE (X-O)");
    displayScoreboard();
    board_.display();

    while (!board_.isGameOver()) {
        Player& currentPlayer = *players_[currentIdx];
        bool moveAccepted = false;

        while (!moveAccepted) {
            try {
                int move = currentPlayer.chooseMove(board_);
                board_.placeMark(move, currentPlayer.getSymbol());
                moveAccepted = true;
            } catch (const InvalidMoveException& ex) {
                ConsoleUI::printError(ex.what());
            }
        }

        board_.display();

        if (board_.checkWin(currentPlayer.getSymbol())) {
            ConsoleUI::printSuccess(">>> " + currentPlayer.getName() + " (" +
                                    currentPlayer.getSymbol() + ") WINS THE ROUND! <<<");
            if (currentIdx == 0) {
                ++player1Wins_;
            } else {
                ++player2Wins_;
            }
            displayScoreboard();
            return;
        }

        if (board_.isDraw()) {
            ConsoleUI::printInfo(">>> IT'S A DRAW! Well played! <<<");
            ++draws_;
            displayScoreboard();
            return;
        }

        currentIdx = 1 - currentIdx;
    }
}

void Game::runSession() {
    bool keepPlaying = true;
    while (keepPlaying) {
        playRound();

        std::cout << "\nWhat would you like to do next?\n"
                  << "  1. Play New Round\n"
                  << "  2. Reset Score & Play New Round\n"
                  << "  3. Return to Main Menu\n";
        int choice = ConsoleUI::readIntInRange("Choose an option (1-3): ", 1, 3);

        if (choice == 2) {
            resetScores();
            ConsoleUI::printInfo("Scores have been reset.");
        } else if (choice == 3) {
            keepPlaying = false;
        }
    }
}

} // namespace TicTacToe
