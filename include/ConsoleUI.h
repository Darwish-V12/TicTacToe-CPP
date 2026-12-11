#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include <string>

namespace TicTacToe {

/**
 * @brief Utility class for cross-platform styled ANSI console output.
 */
class ConsoleUI {
public:
    static const std::string RESET;
    static const std::string BOLD;
    static const std::string DIM;
    static const std::string RED;
    static const std::string GREEN;
    static const std::string YELLOW;
    static const std::string BLUE;
    static const std::string CYAN;
    static const std::string WHITE;

    static void enableColors();
    static void clearScreen();
    static void printHeader(const std::string& title);
    static void printDivider(int width = 50);
    static void printError(const std::string& msg);
    static void printSuccess(const std::string& msg);
    static void printInfo(const std::string& msg);
    static int readIntInRange(const std::string& prompt, int minVal, int maxVal);
};

} // namespace TicTacToe

#endif // CONSOLE_UI_H
