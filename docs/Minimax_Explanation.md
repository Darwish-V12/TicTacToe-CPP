# Explanation of the Minimax Algorithm (Unbeatable AI)

## 1. Overview
**Minimax** is a recursive, backtracking decision-making algorithm used in two-player, zero-sum, perfect-information games such as Tic-Tac-Toe. It assumes both players play optimally:
- **Maximizing Player (AI):** tries to choose the move that yields the **maximum** possible score.
- **Minimizing Player (Human):** tries to choose the move that yields the **minimum** possible score for the AI.

Because a $3\times 3$ Tic-Tac-Toe board has a small state space (at most $9! = 362{,}880$ terminal paths, and far fewer unique states), Minimax explores the entire game tree to terminal states and mathematically guarantees that the AI **never loses**.

---

## 2. Utility (Scoring) Function with Depth Preference
In `MinimaxStrategy::minimax`, terminal states are scored using the recursion depth `depth`:

| Terminal Outcome | Score Formula | Reason |
| :--- | :---: | :--- |
| **AI Wins** | $+10 - \text{depth}$ | Prefers winning in **fewer moves** (`minimax` starts at `depth = 0` after the root move, so an immediate 1-move win scores $10$, while winning 2 plies deeper scores $8$). |
| **Human Wins** | $\text{depth} - 10$ | If a loss were ever forced, prefers delaying it as long as possible. |
| **Draw** | $0$ | Neutral outcome; strictly better than any loss. |

---

## 3. Step-by-Step Working
1. For each empty cell $c$ on the current board:
   - Place the AI's mark on $c$.
   - Recursively evaluate the resulting position assuming it is now the Human's turn (`isMaximizing = false`).
   - Undo the move (`board.clearCell(c)`) to restore the board.
2. During the Human's simulated turn (`isMaximizing = false`), try every empty cell for the Human and pick the **minimum** returned score.
3. During the AI's simulated turn (`isMaximizing = true`), try every empty cell for the AI and pick the **maximum** returned score.
4. At the root call (`selectMove`), pick the empty cell that produced the highest score.

---

## 4. Optimization: Alpha-Beta Pruning & Opening Book
To keep the response instantaneous even on early turns, two optimizations are applied:
1. **Alpha-Beta Pruning:** Tracks `alpha` (best guaranteed score for Maximizer) and `beta` (best guaranteed score for Minimizer). Whenever `beta <= alpha`, the remaining sibling branches cannot influence the final decision and are pruned immediately without changing the optimal move.
2. **Opening Symmetry Shortcut:** On a completely empty board (9 empty cells), placing on the center (`cell 5`) is provably optimal and avoids evaluating redundant symmetric rotations.

---

## 5. Complexity Analysis
- **Worst-Case Time Complexity (without pruning):** $O(b^d)$, where branching factor $b \le 9$ and depth $d \le 9$.
- **With Alpha-Beta Pruning:** Reduced dramatically in practice to $O(b^{d/2})$ in best move ordering (typically under a few thousand nodes, executing in $< 1\text{ ms}$).
- **Space Complexity:** $O(d)$ ($d \le 9$) for the recursion call stack, since the board is mutated and restored in place via backtracking.

---

## 6. Verification
In `tests/test_tictactoe.cpp`, the function `testMinimaxUnbeatable()` exhaustively plays **every single possible human move sequence** against `MinimaxStrategy` (both when the human goes first and when the AI goes first) and asserts that the human achieves **0 wins**.
