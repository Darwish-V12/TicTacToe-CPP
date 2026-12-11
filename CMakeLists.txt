cmake_minimum_required(VERSION 3.14)
project(TicTacToeOOP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(ENGINE_SOURCES
    src/ConsoleUI.cpp
    src/Board.cpp
    src/RandomStrategy.cpp
    src/MediumStrategy.cpp
    src/MinimaxStrategy.cpp
)

set(CONSOLE_SOURCES
    ${ENGINE_SOURCES}
    src/Player.cpp
    src/HumanPlayer.cpp
    src/ComputerPlayer.cpp
    src/Game.cpp
)

add_executable(tictactoe ${CONSOLE_SOURCES} src/main.cpp)
target_include_directories(tictactoe PRIVATE include)

add_executable(test_tictactoe ${CONSOLE_SOURCES} tests/test_tictactoe.cpp)
target_include_directories(test_tictactoe PRIVATE include)

if(WIN32)
    add_executable(tictactoe_gui WIN32 ${ENGINE_SOURCES} src/TicTacToeGUI.cpp src/main_gui.cpp)
    target_include_directories(tictactoe_gui PRIVATE include)
    target_link_libraries(tictactoe_gui PRIVATE gdiplus gdi32 user32)
endif()

if(MSVC)
    target_compile_options(tictactoe PRIVATE /W4)
    target_compile_options(test_tictactoe PRIVATE /W4)
    if(WIN32)
        target_compile_options(tictactoe_gui PRIVATE /W4)
    endif()
else()
    target_compile_options(tictactoe PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(test_tictactoe PRIVATE -Wall -Wextra -Wpedantic)
    if(WIN32)
        target_compile_options(tictactoe_gui PRIVATE -Wall -Wextra)
    endif()
endif()

enable_testing()
add_test(NAME TicTacToeUnitTests COMMAND test_tictactoe)
