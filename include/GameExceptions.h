#ifndef GAME_EXCEPTIONS_H
#define GAME_EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace TicTacToe {

/**
 * @brief Base exception class for all Tic-Tac-Toe game errors.
 */
class GameException : public std::runtime_error {
public:
    explicit GameException(const std::string& message)
        : std::runtime_error(message) {}
};

/**
 * @brief Thrown when a player attempts an invalid or out-of-bounds move.
 */
class InvalidMoveException : public GameException {
public:
    explicit InvalidMoveException(const std::string& message)
        : GameException(message) {}
};

/**
 * @brief Thrown when invalid configuration or menu input is encountered.
 */
class InvalidConfigurationException : public GameException {
public:
    explicit InvalidConfigurationException(const std::string& message)
        : GameException(message) {}
};

/**
 * @brief Thrown when standard input reaches EOF (e.g., Ctrl+Z / Ctrl+D).
 */
class InputStreamClosedException : public GameException {
public:
    explicit InputStreamClosedException(const std::string& message)
        : GameException(message) {}
};

} // namespace TicTacToe

#endif // GAME_EXCEPTIONS_H
