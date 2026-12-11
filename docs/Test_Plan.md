# Tic-Tac-Toe (X-O) — Testing Plan & Test Cases

All automated unit tests are implemented in `tests/test_tictactoe.cpp` using a custom Release-safe `CHECK()` helper (active in both Debug and Release `-DNDEBUG` builds).

| Test ID | Category | Scenario / Input | Expected Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| **TC-01** | Win Detection | Horizontal rows `{1,2,3}`, `{4,5,6}`, `{7,8,9}` for both `X` and `O` | `checkWin() == true`, `getWinner() == mark`, and `getWinningLine()` matches the 3 winning cells | PASS |
| **TC-02** | Win Detection | Vertical columns `{1,4,7}`, `{2,5,8}`, `{3,6,9}` for both `X` and `O` | `checkWin() == true`, `getWinner() == mark`, and `getWinningLine()` matches the 3 winning cells | PASS |
| **TC-03** | Win Detection | Diagonals `{1,5,9}` and `{3,5,7}` for both `X` and `O` | `checkWin() == true`, `getWinner() == mark`, and `getWinningLine()` matches the 3 winning cells | PASS |
| **TC-04** | Draw Detection | Full 9-cell board with no 3-in-a-row line | `isFull() == true`, `isDraw() == true`, `getWinner() == ' '`, and `getWinningLine() == {0,0,0}` | PASS |
| **TC-05** | Error Handling | Placing mark on an already occupied cell (e.g., cell `5`) | Throws `InvalidMoveException` | PASS |
| **TC-06** | Error Handling | Placing mark out of bounds (both cell `0` and cell `10`) | Throws `InvalidMoveException` | PASS |
| **TC-07** | Error Handling | Placing invalid character (e.g., `'Z'`) | Throws `InvalidMoveException` | PASS |
| **TC-08** | Easy AI | `RandomStrategy::selectMove` on partially filled board | Always selects a valid unoccupied cell | PASS |
| **TC-09** | Medium AI | AI has 2-in-a-row (`1, 2`) and cell `3` is empty | `MediumStrategy` selects cell `3` to win | PASS |
| **TC-10** | Medium AI | Opponent has 2-in-a-row (`1, 5`) and cell `9` is empty | `MediumStrategy` selects cell `9` to block | PASS |
| **TC-11** | Hard AI | Exhaustive game-tree test against all possible human move sequences (AI 1st & AI 2nd) | `MinimaxStrategy` records **0 losses** | PASS |
| **TC-12** | OOP / Strategy | Swapping `ComputerPlayer` strategy at runtime & calling via `Player*` | Strategy updates cleanly and polymorphic `chooseMove()` succeeds | PASS |
| **TC-13** | ConsoleUI / EOF | Invalid inputs (`abc`, `0`, `3.5`, `5 5`, `10`) then `7`, plus closed `stdin` (EOF) | Bad inputs rejected; valid `7` accepted; EOF throws `InputStreamClosedException` | PASS |
| **TC-14** | HumanPlayer | Selecting occupied cell `5` then empty cell `3` via redirected input | Rejects `5` and returns `3` | PASS |
| **TC-15** | Game Loop | Full PvP win (Player 1 as `O`), scoreboard color match, `resetScores()`, draw, duplicate symbols | Scores update, `O` renders RED & `X` renders BLUE in scoreboard, duplicate symbols throw `InvalidConfigurationException` | PASS |
