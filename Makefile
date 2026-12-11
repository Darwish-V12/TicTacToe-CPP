CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude

ENGINE_SRCS := src/ConsoleUI.cpp \
               src/Board.cpp \
               src/RandomStrategy.cpp \
               src/MediumStrategy.cpp \
               src/MinimaxStrategy.cpp

CORE_SRCS := $(ENGINE_SRCS) \
             src/Player.cpp \
             src/HumanPlayer.cpp \
             src/ComputerPlayer.cpp \
             src/Game.cpp

TARGET      := tictactoe
GUI_TARGET  := tictactoe_gui.exe
TEST_TARGET := test_tictactoe

.PHONY: all gui test run clean

all: $(TARGET)

$(TARGET): $(CORE_SRCS) src/main.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

gui: $(ENGINE_SRCS) src/TicTacToeGUI.cpp src/main_gui.cpp
	$(CXX) -std=c++17 -Wall -Wextra -O2 -Iinclude $^ -o $(GUI_TARGET) -lgdiplus -lgdi32 -luser32 -mwindows

$(TEST_TARGET): $(CORE_SRCS) tests/test_tictactoe.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(TARGET).exe $(TEST_TARGET).exe $(GUI_TARGET)
