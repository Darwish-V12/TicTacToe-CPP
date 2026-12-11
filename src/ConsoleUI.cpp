#include "ConsoleUI.h"
#include "GameExceptions.h"
#include <iostream>
#include <limits>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#endif

namespace TicTacToe {

const std::string ConsoleUI::RESET  = "\033[0m";
const std::string ConsoleUI::BOLD   = "\033[1m";
const std::string ConsoleUI::DIM    = "\033[2m";
const std::string ConsoleUI::RED    = "\033[31m";
const std::string ConsoleUI::GREEN  = "\033[32m";
const std::string ConsoleUI::YELLOW = "\033[33m";
const std::string ConsoleUI::BLUE   = "\033[34m";
const std::string ConsoleUI::CYAN   = "\033[36m";
const std::string ConsoleUI::WHITE  = "\033[37m";

void ConsoleUI::enableColors() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

void ConsoleUI::clearScreen() {
    // Standard ANSI clear screen without calling system() for safety
    std::cout << "\033[2J\033[H";
}

void ConsoleUI::printHeader(const std::string& title) {
    std::cout << "\n" << CYAN << BOLD
              << "==================================================\n"
              << "   " << title << "\n"
              << "=================================================="
              << RESET << "\n";
}

void ConsoleUI::printDivider(int width) {
    std::cout << DIM << std::string(static_cast<size_t>(width), '-') << RESET << "\n";
}

void ConsoleUI::printError(const std::string& msg) {
    std::cout << RED << BOLD << "[Error] " << RESET << RED << msg << RESET << "\n";
}

void ConsoleUI::printSuccess(const std::string& msg) {
    std::cout << GREEN << BOLD << msg << RESET << "\n";
}

void ConsoleUI::printInfo(const std::string& msg) {
    std::cout << YELLOW << msg << RESET << "\n";
}

int ConsoleUI::readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw InputStreamClosedException("Input stream closed (EOF).");
        }
        std::stringstream ss(line);
        int value = 0;
        char leftover = '\0';
        if ((ss >> value) && !(ss >> leftover) && value >= minVal && value <= maxVal) {
            return value;
        }
        printError("Please enter a valid integer between " + std::to_string(minVal) +
                   " and " + std::to_string(maxVal) + ".");
    }
}

} // namespace TicTacToe
