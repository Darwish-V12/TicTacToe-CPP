#ifndef TICTACTOE_GUI_H
#define TICTACTOE_GUI_H

#include "Board.h"
#include "Strategy.h"
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
namespace Gdiplus {
class Graphics;
}
#endif

namespace TicTacToe {

/**
 * @brief Modern Winter Edition native Windows desktop GUI for Tic-Tac-Toe (X-O).
 *
 * Features:
 * - Zero external libraries (built strictly on Win32 + GDI+, dynamic DWM dark titlebar,
 *   and dynamic WinMM procedural chimes).
 * - Two Winter themes: "Winter Night" (Aurora + Frosted Glass + Dark Titlebar)
 *   and "Icy Frost" (Crisp high-contrast snow-white cards with soft drop shadows).
 * - Vector Snowman & snowy pine landscape in the header + live gentle snowfall.
 * - Smooth pop-in animations for X/O marks, animated glowing winning line,
 *   and winter celebration sparkles.
 * - Full Separation of Concerns: directly reuses Board and Strategy/MinimaxStrategy.
 */
class TicTacToeGUI {
public:
    enum class Mode { PlayerVsPlayer, PlayerVsComputer };
    enum class Difficulty { Easy, Medium, Hard };

    TicTacToeGUI();
    ~TicTacToeGUI();

    TicTacToeGUI(const TicTacToeGUI&) = delete;
    TicTacToeGUI& operator=(const TicTacToeGUI&) = delete;

    /**
     * @brief Creates the window and runs the desktop event loop.
     * @return Process exit code (0 on normal exit).
     */
    int run();

private:
    struct Rect {
        float x;
        float y;
        float w;
        float h;

        bool contains(float px, float py) const {
            return px >= x && px <= (x + w) && py >= y && py <= (y + h);
        }
    };

    struct Snowflake {
        float x;
        float y;
        float radius;
        float speedY;
        float driftAmp;
        float driftFreq;
        float phase;
        uint8_t alpha;
    };

    struct Sparkle {
        float x;
        float y;
        float vx;
        float vy;
        float life;      // 1.0 -> 0.0
        float size;
        int colorKind;   // 0 = mint, 1 = ice blue, 2 = warm gold, 3 = snow white
    };

    static constexpr float LOGICAL_W = 560.0f;
    static constexpr float LOGICAL_H = 800.0f;

    // Core OOP game engine state
    Board board_;
    Mode mode_;
    Difficulty difficulty_;
    std::unique_ptr<Strategy> aiStrategy_;

    char player1Symbol_;     // 'X' or 'O'
    bool player1Starts_;     // true = P1/You starts, false = P2/Computer starts
    bool player1Turn_;       // true = P1/You turn, false = P2/Computer turn
    bool roundOver_;
    bool aiThinking_;

    // Visual & UX toggles
    bool darkMode_;          // true = Winter Night, false = Icy Frost
    bool snowEnabled_;       // Animated snowfall toggle
    bool soundEnabled_;      // Gentle procedural winter chimes toggle

    int player1Wins_;
    int player2Wins_;
    int draws_;

    std::array<int, 3> winningLine_;
    std::wstring statusText_;
    int statusTone_; // 0 = X blue, 1 = O red, 2 = win mint, 3 = draw amber

    // Hover & animation state
    int hoverCell_;       // 1..9 or 0
    int hoverButtonId_;   // 0 = none, 1..N = control buttons
    float animTime_;
    std::array<float, 9> cellAnim_; // 0.0 -> 1.0 pop-in progress per cell
    float winLineProgress_;         // 0.0 -> 1.0 sweep animation on win
    std::vector<Snowflake> snowflakes_;
    std::vector<Sparkle> sparkles_;

    // Procedural WAV sound buffers (kept alive for safe SND_ASYNC playback)
    std::vector<uint8_t> sndMoveX_;
    std::vector<uint8_t> sndMoveO_;
    std::vector<uint8_t> sndWin_;
    std::vector<uint8_t> sndDraw_;
    std::vector<uint8_t> sndClick_;

    // Game logic helpers
    void rebuildStrategy();
    void startNewRound();
    void resetScores();
    void handleCellClick(int cellNumber);
    void executeComputerMove();
    void finishMoveCheck(bool movedByPlayer1);
    void updateTurnStatus();
    char player2Symbol() const { return (player1Symbol_ == 'X') ? 'O' : 'X'; }
    char currentTurnSymbol() const { return player1Turn_ ? player1Symbol_ : player2Symbol(); }
    bool isHumanTurn() const {
        return !roundOver_ && !aiThinking_ && (mode_ == Mode::PlayerVsPlayer || player1Turn_);
    }

    // Visual effect helpers
    void initSnowflakes();
    void spawnWinSparkles();
    void updateAnimations(float dt);
    void initSounds();
    void playWavBuffer(const std::vector<uint8_t>& wav) const;

    // UI geometry helpers
    static Rect getCellRect(int cellNumber);
    Rect getButtonRect(int buttonId) const;
    int hitTestCell(float lx, float ly) const;
    int hitTestButton(float lx, float ly) const;

#ifdef _WIN32
    static constexpr UINT_PTR AI_TIMER_ID   = 101;
    static constexpr UINT_PTR ANIM_TIMER_ID = 102;
    HWND hwnd_;
    float dpiScale_;
    bool trackingMouse_;
    HMODULE winmmLib_;
    using PlaySoundWFn = BOOL(WINAPI*)(LPCWSTR, HMODULE, DWORD);
    PlaySoundWFn playSoundFn_;

    static LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    LRESULT handleMessage(UINT msg, WPARAM wParam, LPARAM lParam);

    void applyWindowTheme();
    void scheduleAIMove();
    void cancelAIMove();
    void requestRepaint();
    void handleButtonClick(int buttonId);

    void render(Gdiplus::Graphics& g) const;
#endif
};

} // namespace TicTacToe

#endif // TICTACTOE_GUI_H
