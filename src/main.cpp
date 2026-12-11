#include "ComputerPlayer.h"
#include "ConsoleUI.h"
#include "Game.h"
#include "GameExceptions.h"
#include "HumanPlayer.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"
#include "RandomStrategy.h"
#include <iostream>
#include <memory>
#include <string>

using namespace TicTacToe;

namespace {

std::unique_ptr<Strategy> chooseDifficulty() {
    std::cout << "\nSelect Computer Difficulty:\n"
              << "  1. Easy   (Random moves)\n"
              << "  2. Medium (Wins & blocks threats)\n"
              << "  3. Hard   (Minimax - Unbeatable)\n";
    int diff = ConsoleUI::readIntInRange("Choose difficulty (1-3): ", 1, 3);

    switch (diff) {
        case 1: return std::make_unique<RandomStrategy>();
        case 2: return std::make_unique<MediumStrategy>();
        default: return std::make_unique<MinimaxStrategy>();
    }
}

std::string readName(const std::string& prompt, const std::string& fallback) {
    std::cout << prompt;
    std::string name;
    if (!std::getline(std::cin, name)) {
        throw InputStreamClosedException("Input stream closed (EOF).");
    }
    if (name.empty()) {
        return fallback;
    }
    return name;
}

} // namespace

int main() {
    ConsoleUI::enableColors();

    try {
        while (true) {
            ConsoleUI::printHeader("TIC-TAC-TOE (X-O) - OOP C++ PROJECT");
            std::cout << "Select Game Mode:\n"
                      << "  1. Player vs Player\n"
                      << "  2. Player vs Computer\n"
                      << "  3. Exit\n";

            int mode = ConsoleUI::readIntInRange("Enter choice (1-3): ", 1, 3);
            if (mode == 3) {
                ConsoleUI::printInfo("Thanks for playing Tic-Tac-Toe! Goodbye.");
                break;
            }

            if (mode == 1) {
                std::string p1Name = readName("Enter Player 1 name (default: Player 1): ", "Player 1");
                std::string p2Name = readName("Enter Player 2 name (default: Player 2): ", "Player 2");

                std::cout << "\nChoose symbol for " << p1Name << ":\n"
                          << "  1. X\n"
                          << "  2. O\n";
                int symChoice = ConsoleUI::readIntInRange("Choice (1-2): ", 1, 2);
                char p1Sym = (symChoice == 1) ? 'X' : 'O';
                char p2Sym = (p1Sym == 'X') ? 'O' : 'X';

                std::cout << "\nWho moves first?\n"
                          << "  1. " << p1Name << " (" << p1Sym << ")\n"
                          << "  2. " << p2Name << " (" << p2Sym << ")\n";
                int firstChoice = ConsoleUI::readIntInRange("Choice (1-2): ", 1, 2);

                auto p1 = std::make_unique<HumanPlayer>(p1Name, p1Sym);
                auto p2 = std::make_unique<HumanPlayer>(p2Name, p2Sym);

                Game game(std::move(p1), std::move(p2), firstChoice - 1);
                game.runSession();
            } else if (mode == 2) {
                std::string humanName = readName("Enter your name (default: You): ", "You");

                std::cout << "\nChoose your symbol:\n"
                          << "  1. X\n"
                          << "  2. O\n";
                int symChoice = ConsoleUI::readIntInRange("Choice (1-2): ", 1, 2);
                char humanSym = (symChoice == 1) ? 'X' : 'O';
                char aiSym = (humanSym == 'X') ? 'O' : 'X';

                auto strategy = chooseDifficulty();

                std::cout << "\nWho moves first?\n"
                          << "  1. " << humanName << " (" << humanSym << ")\n"
                          << "  2. Computer (" << aiSym << ")\n";
                int firstChoice = ConsoleUI::readIntInRange("Choice (1-2): ", 1, 2);

                auto human = std::make_unique<HumanPlayer>(humanName, humanSym);
                auto ai = std::make_unique<ComputerPlayer>("Computer", aiSym, std::move(strategy));

                Game game(std::move(human), std::move(ai), firstChoice - 1);
                game.runSession();
            }
        }
    } catch (const InputStreamClosedException&) {
        ConsoleUI::printInfo("\nInput stream closed (EOF). Exiting Tic-Tac-Toe cleanly.");
        return 0;
    } catch (const GameException& ex) {
        ConsoleUI::printError(std::string("Fatal game error: ") + ex.what());
        return 1;
    } catch (const std::exception& ex) {
        ConsoleUI::printError(std::string("Unexpected error: ") + ex.what());
        return 1;
    }

    return 0;
}
