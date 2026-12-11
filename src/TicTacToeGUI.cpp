#ifdef _WIN32
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#endif

#include "TicTacToeGUI.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"
#include "RandomStrategy.h"
#include <algorithm>
#include <cmath>
#include <random>

#ifdef _WIN32
#include <windows.h>
#include <windowsx.h>
#include <gdiplus.h>
#endif

namespace TicTacToe {

namespace {

// Control Button IDs
constexpr int BTN_SNOW        = 1;
constexpr int BTN_SOUND       = 2;
constexpr int BTN_THEME       = 3;
constexpr int BTN_MODE_PVP    = 4;
constexpr int BTN_MODE_PVC    = 5;
constexpr int BTN_DIFF_EASY   = 6;
constexpr int BTN_DIFF_MEDIUM = 7;
constexpr int BTN_DIFF_HARD   = 8;
constexpr int BTN_SYM_X       = 9;
constexpr int BTN_SYM_O       = 10;
constexpr int BTN_FIRST_P1    = 11;
constexpr int BTN_FIRST_P2    = 12;
constexpr int BTN_NEW_ROUND   = 13;
constexpr int BTN_RESET_SCORE = 14;
constexpr int BTN_COUNT       = 14;

constexpr float PI_F = 3.14159265f;

// ==============================================================================
// Procedural In-Memory PCM WAV Generator (Soft Winter Chimes — Zero Audio Files)
// ==============================================================================
struct ToneSpec {
    double freqHz;
    double startSec;
    double durationSec;
    double volume;
};

std::vector<uint8_t> buildToneWav(const std::vector<ToneSpec>& notes) {
    constexpr uint32_t sampleRate = 22050;
    double totalSec = 0.05;
    for (const auto& n : notes) {
        totalSec = std::max(totalSec, n.startSec + n.durationSec);
    }

    uint32_t numSamples = static_cast<uint32_t>(totalSec * sampleRate);
    uint32_t dataBytes = numSamples * sizeof(int16_t);
    std::vector<uint8_t> wav(44 + dataBytes, 0);

    auto writeU32 = [&](size_t off, uint32_t v) {
        wav[off + 0] = static_cast<uint8_t>(v & 0xFF);
        wav[off + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
        wav[off + 2] = static_cast<uint8_t>((v >> 16) & 0xFF);
        wav[off + 3] = static_cast<uint8_t>((v >> 24) & 0xFF);
    };
    auto writeU16 = [&](size_t off, uint16_t v) {
        wav[off + 0] = static_cast<uint8_t>(v & 0xFF);
        wav[off + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
    };

    // Standard RIFF/WAVE PCM header (16-bit mono)
    wav[0] = 'R'; wav[1] = 'I'; wav[2] = 'F'; wav[3] = 'F';
    writeU32(4, 36 + dataBytes);
    wav[8] = 'W'; wav[9] = 'A'; wav[10] = 'V'; wav[11] = 'E';
    wav[12] = 'f'; wav[13] = 'm'; wav[14] = 't'; wav[15] = ' ';
    writeU32(16, 16);
    writeU16(20, 1);              // PCM
    writeU16(22, 1);              // Mono
    writeU32(24, sampleRate);
    writeU32(28, sampleRate * 2); // Byte rate
    writeU16(32, 2);              // Block align
    writeU16(34, 16);             // Bits per sample
    wav[36] = 'd'; wav[37] = 'a'; wav[38] = 't'; wav[39] = 'a';
    writeU32(40, dataBytes);

    for (uint32_t i = 0; i < numSamples; ++i) {
        double t = static_cast<double>(i) / static_cast<double>(sampleRate);
        double sample = 0.0;
        for (const auto& n : notes) {
            if (t >= n.startSec && t < n.startSec + n.durationSec) {
                double localT = t - n.startSec;
                double env = std::exp(-localT * 9.5); // Soft bell decay
                if (localT < 0.006) {
                    env *= (localT / 0.006); // Smooth attack (no click pop)
                }
                double wave = std::sin(2.0 * 3.14159265358979 * n.freqHz * localT) +
                              0.25 * std::sin(4.0 * 3.14159265358979 * n.freqHz * localT);
                sample += wave * env * n.volume;
            }
        }
        sample = std::max(-0.95, std::min(0.95, sample));
        int16_t pcm = static_cast<int16_t>(sample * 24000.0);
        writeU16(44 + i * 2, static_cast<uint16_t>(pcm));
    }
    return wav;
}

#ifdef _WIN32

float easeOutBack(float t) {
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    constexpr float c1 = 1.70158f;
    constexpr float c3 = c1 + 1.0f;
    float u = t - 1.0f;
    return 1.0f + c3 * u * u * u + c1 * u * u;
}

struct ThemePalette {
    Gdiplus::Color bgTop;
    Gdiplus::Color bgBottom;
    Gdiplus::Color headerTop;
    Gdiplus::Color headerBottom;
    Gdiplus::Color hillBack;
    Gdiplus::Color hillFront;
    Gdiplus::Color cardBg;
    Gdiplus::Color cardBorder;
    Gdiplus::Color cardHighlight;
    Gdiplus::Color shadowColor;
    Gdiplus::Color cellBg;
    Gdiplus::Color cellHoverBg;
    Gdiplus::Color cellBorder;
    Gdiplus::Color cellWinBg;
    Gdiplus::Color cellWinBorder;
    Gdiplus::Color textPrimary;
    Gdiplus::Color textMuted;
    Gdiplus::Color pillBg;
    Gdiplus::Color pillHoverBg;
    Gdiplus::Color pillActiveBg;
    Gdiplus::Color pillActiveText;
    Gdiplus::Color xColor;
    Gdiplus::Color xGlow;
    Gdiplus::Color xGhost;
    Gdiplus::Color oColor;
    Gdiplus::Color oGlow;
    Gdiplus::Color oGhost;
    Gdiplus::Color winLineColor;
    Gdiplus::Color drawColor;
    Gdiplus::Color primaryBtnTop;
    Gdiplus::Color primaryBtnBottom;
    Gdiplus::Color primaryBtnHoverTop;
    Gdiplus::Color primaryBtnHoverBottom;
    Gdiplus::Color secondaryBtnBg;
    Gdiplus::Color secondaryBtnHover;
    Gdiplus::Color secondaryBtnBorder;
    Gdiplus::Color snowColor;
};

ThemePalette getPalette(bool dark) {
    if (dark) {
        // Winter Night — Deep Arctic Sky + Aurora + Frosted Dark Glass
        return {
            Gdiplus::Color(255, 8, 15, 34),      // bgTop (#080F22)
            Gdiplus::Color(255, 16, 30, 58),     // bgBottom (#101E3A)
            Gdiplus::Color(255, 7, 16, 38),      // headerTop
            Gdiplus::Color(255, 22, 58, 108),    // headerBottom
            Gdiplus::Color(255, 34, 64, 102),    // hillBack
            Gdiplus::Color(255, 206, 228, 248),  // hillFront (moonlit snow)
            Gdiplus::Color(225, 22, 35, 62),     // cardBg (frosted dark glass)
            Gdiplus::Color(255, 56, 86, 130),    // cardBorder
            Gdiplus::Color(90, 186, 230, 253),   // cardHighlight
            Gdiplus::Color(90, 2, 6, 18),        // shadowColor
            Gdiplus::Color(235, 15, 26, 48),     // cellBg
            Gdiplus::Color(245, 32, 52, 88),     // cellHoverBg
            Gdiplus::Color(255, 62, 92, 136),    // cellBorder
            Gdiplus::Color(235, 14, 72, 58),     // cellWinBg
            Gdiplus::Color(255, 52, 211, 153),   // cellWinBorder
            Gdiplus::Color(255, 241, 245, 249),  // textPrimary
            Gdiplus::Color(255, 148, 175, 208),  // textMuted
            Gdiplus::Color(220, 14, 24, 44),     // pillBg
            Gdiplus::Color(240, 38, 60, 98),     // pillHoverBg
            Gdiplus::Color(255, 14, 165, 233),   // pillActiveBg (icy cyan-blue)
            Gdiplus::Color(255, 255, 255, 255),  // pillActiveText
            Gdiplus::Color(255, 56, 189, 248),   // xColor (icy sky #38BDF8)
            Gdiplus::Color(75, 56, 189, 248),    // xGlow
            Gdiplus::Color(90, 56, 189, 248),    // xGhost
            Gdiplus::Color(255, 251, 113, 133),  // oColor (winter berry #FB7185)
            Gdiplus::Color(75, 251, 113, 133),   // oGlow
            Gdiplus::Color(90, 251, 113, 133),   // oGhost
            Gdiplus::Color(255, 52, 211, 153),   // winLineColor (#34D399)
            Gdiplus::Color(255, 251, 191, 36),   // drawColor (#FBBF24)
            Gdiplus::Color(255, 14, 165, 233),   // primaryBtnTop
            Gdiplus::Color(255, 37, 99, 235),    // primaryBtnBottom
            Gdiplus::Color(255, 56, 189, 248),   // primaryBtnHoverTop
            Gdiplus::Color(255, 59, 130, 246),   // primaryBtnHoverBottom
            Gdiplus::Color(225, 24, 38, 66),     // secondaryBtnBg
            Gdiplus::Color(245, 42, 64, 102),    // secondaryBtnHover
            Gdiplus::Color(255, 76, 108, 150),   // secondaryBtnBorder
            Gdiplus::Color(255, 235, 248, 255)   // snowColor
        };
    }

    // Icy Frost — Crisp Alpine Morning + High-Contrast Elevated Snow Cards
    return {
        Gdiplus::Color(255, 224, 240, 254),  // bgTop (#E0F0FE)
        Gdiplus::Color(255, 241, 245, 251),  // bgBottom (#F1F5FB)
        Gdiplus::Color(255, 15, 41, 78),     // headerTop (#0F294E)
        Gdiplus::Color(255, 29, 98, 196),    // headerBottom (#1D62C4)
        Gdiplus::Color(255, 147, 197, 253),  // hillBack
        Gdiplus::Color(255, 248, 252, 255),  // hillFront (bright snow)
        Gdiplus::Color(242, 255, 255, 255),  // cardBg (crisp frosted white)
        Gdiplus::Color(255, 186, 212, 238),  // cardBorder (clear icy outline)
        Gdiplus::Color(255, 255, 255, 255),  // cardHighlight
        Gdiplus::Color(28, 15, 41, 78),      // shadowColor (soft alpine shadow)
        Gdiplus::Color(255, 242, 247, 253),  // cellBg (subtle icy tint vs white card)
        Gdiplus::Color(255, 224, 242, 254),  // cellHoverBg
        Gdiplus::Color(255, 148, 184, 222),  // cellBorder (crisp contrast!)
        Gdiplus::Color(255, 209, 250, 229),  // cellWinBg
        Gdiplus::Color(255, 16, 185, 129),   // cellWinBorder
        Gdiplus::Color(255, 15, 23, 42),     // textPrimary
        Gdiplus::Color(255, 71, 85, 105),    // textMuted
        Gdiplus::Color(255, 238, 245, 253),  // pillBg
        Gdiplus::Color(255, 219, 234, 254),  // pillHoverBg
        Gdiplus::Color(255, 29, 78, 216),    // pillActiveBg
        Gdiplus::Color(255, 255, 255, 255),  // pillActiveText
        Gdiplus::Color(255, 2, 132, 199),    // xColor (#0284C7)
        Gdiplus::Color(55, 2, 132, 199),     // xGlow
        Gdiplus::Color(75, 2, 132, 199),     // xGhost
        Gdiplus::Color(255, 225, 29, 72),    // oColor (winter berry #E11D48)
        Gdiplus::Color(55, 225, 29, 72),     // oGlow
        Gdiplus::Color(75, 225, 29, 72),     // oGhost
        Gdiplus::Color(255, 5, 150, 105),    // winLineColor (#059669)
        Gdiplus::Color(255, 217, 119, 6),    // drawColor (#D97706)
        Gdiplus::Color(255, 2, 132, 199),    // primaryBtnTop
        Gdiplus::Color(255, 29, 78, 216),    // primaryBtnBottom
        Gdiplus::Color(255, 14, 165, 233),   // primaryBtnHoverTop
        Gdiplus::Color(255, 37, 99, 235),    // primaryBtnHoverBottom
        Gdiplus::Color(255, 255, 255, 255),  // secondaryBtnBg
        Gdiplus::Color(255, 239, 246, 255),  // secondaryBtnHover
        Gdiplus::Color(255, 148, 184, 222),  // secondaryBtnBorder
        Gdiplus::Color(255, 255, 255, 255)   // snowColor
    };
}

void buildRoundedRect(Gdiplus::GraphicsPath& path, float x, float y, float w, float h, float r) {
    float d = r * 2.0f;
    if (d > w) d = w;
    if (d > h) d = h;
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

void fillRoundRect(Gdiplus::Graphics& g, float x, float y, float w, float h, float r, const Gdiplus::Color& fill) {
    Gdiplus::GraphicsPath path;
    buildRoundedRect(path, x, y, w, h, r);
    Gdiplus::SolidBrush brush(fill);
    g.FillPath(&brush, &path);
}

void drawRoundRect(Gdiplus::Graphics& g, float x, float y, float w, float h, float r,
                   const Gdiplus::Color& fill, const Gdiplus::Color& border, float borderW = 1.5f) {
    Gdiplus::GraphicsPath path;
    buildRoundedRect(path, x, y, w, h, r);
    Gdiplus::SolidBrush brush(fill);
    g.FillPath(&brush, &path);
    if (borderW > 0.0f) {
        Gdiplus::Pen pen(border, borderW);
        g.DrawPath(&pen, &path);
    }
}

void drawElevatedCard(Gdiplus::Graphics& g, float x, float y, float w, float h, float r,
                      const ThemePalette& p) {
    // Soft two-layer drop shadow
    Gdiplus::Color sh1(static_cast<BYTE>(p.shadowColor.GetA() / 2),
                       p.shadowColor.GetR(), p.shadowColor.GetG(), p.shadowColor.GetB());
    fillRoundRect(g, x + 1.0f, y + 5.0f, w, h, r, sh1);
    fillRoundRect(g, x, y + 3.0f, w, h, r, p.shadowColor);

    // Frosted glass body + border
    drawRoundRect(g, x, y, w, h, r, p.cardBg, p.cardBorder, 1.5f);

    // Subtle icy top-edge shimmer
    Gdiplus::Pen topGlow(p.cardHighlight, 1.0f);
    g.DrawLine(&topGlow, x + r, y + 1.0f, x + w - r, y + 1.0f);
}

void drawGradientButton(Gdiplus::Graphics& g, float x, float y, float w, float h, float r,
                        const Gdiplus::Color& topCol, const Gdiplus::Color& botCol) {
    Gdiplus::GraphicsPath path;
    buildRoundedRect(path, x, y, w, h, r);
    Gdiplus::RectF rect(x, y, w, h);
    Gdiplus::LinearGradientBrush brush(rect, topCol, botCol, Gdiplus::LinearGradientModeVertical);
    g.FillPath(&brush, &path);

    // Subtle glossy top highlight
    Gdiplus::Pen shine(Gdiplus::Color(95, 255, 255, 255), 1.1f);
    g.DrawLine(&shine, x + r, y + 1.2f, x + w - r, y + 1.2f);
}

void drawCenteredText(Gdiplus::Graphics& g, const std::wstring& text,
                      float x, float y, float w, float h,
                      float fontSize, int fontStyle, const Gdiplus::Color& color,
                      Gdiplus::StringAlignment hAlign = Gdiplus::StringAlignmentCenter) {
    Gdiplus::FontFamily family(L"Segoe UI");
    Gdiplus::Font font(&family, fontSize, fontStyle, Gdiplus::UnitPixel);
    Gdiplus::SolidBrush brush(color);
    Gdiplus::StringFormat fmt;
    fmt.SetAlignment(hAlign);
    fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    Gdiplus::RectF rect(x, y, w, h);
    g.DrawString(text.c_str(), -1, &font, rect, &fmt, &brush);
}

void drawSymbolX(Gdiplus::Graphics& g, float x, float y, float w, float h,
                 const Gdiplus::Color& color, const Gdiplus::Color& glowColor,
                 float strokeW, float scale = 1.0f) {
    float cx = x + w * 0.5f;
    float cy = y + h * 0.5f;
    float half = (w * 0.27f) * scale;
    if (half < 1.0f) return;

    if (glowColor.GetA() > 0) {
        Gdiplus::Pen glowPen(glowColor, strokeW + 7.0f);
        glowPen.SetStartCap(Gdiplus::LineCapRound);
        glowPen.SetEndCap(Gdiplus::LineCapRound);
        g.DrawLine(&glowPen, cx - half, cy - half, cx + half, cy + half);
        g.DrawLine(&glowPen, cx + half, cy - half, cx - half, cy + half);
    }

    Gdiplus::Pen pen(color, strokeW);
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    g.DrawLine(&pen, cx - half, cy - half, cx + half, cy + half);
    g.DrawLine(&pen, cx + half, cy - half, cx - half, cy + half);
}

void drawSymbolO(Gdiplus::Graphics& g, float x, float y, float w, float h,
                 const Gdiplus::Color& color, const Gdiplus::Color& glowColor,
                 float strokeW, float scale = 1.0f) {
    float cx = x + w * 0.5f;
    float cy = y + h * 0.5f;
    float radius = (w * 0.28f) * scale;
    if (radius < 1.0f) return;

    if (glowColor.GetA() > 0) {
        Gdiplus::Pen glowPen(glowColor, strokeW + 7.0f);
        g.DrawEllipse(&glowPen, cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    }

    Gdiplus::Pen pen(color, strokeW);
    g.DrawEllipse(&pen, cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
}

// ==============================================================================
// Winter Header Scene Art (Aurora, Stars, Pine Trees, Snow Hills & Cute Snowman)
// ==============================================================================
void drawPineTree(Gdiplus::Graphics& g, float cx, float baseY, float scale, bool dark) {
    Gdiplus::Color trunkCol(255, 92, 64, 51);
    Gdiplus::SolidBrush trunkBrush(trunkCol);
    g.FillRectangle(&trunkBrush, cx - 2.5f * scale, baseY - 6.0f * scale, 5.0f * scale, 7.0f * scale);

    Gdiplus::Color pineDark = dark ? Gdiplus::Color(255, 15, 76, 72) : Gdiplus::Color(255, 22, 101, 78);
    Gdiplus::Color pineSnow = dark ? Gdiplus::Color(220, 210, 235, 255) : Gdiplus::Color(245, 255, 255, 255);
    Gdiplus::SolidBrush pineBrush(pineDark);
    Gdiplus::SolidBrush snowBrush(pineSnow);

    auto drawLayer = [&](float topY, float halfW, float layerH) {
        Gdiplus::PointF pts[3] = {
            {cx, topY},
            {cx - halfW, topY + layerH},
            {cx + halfW, topY + layerH}
        };
        g.FillPolygon(&pineBrush, pts, 3);

        // Snow cap on the tip
        Gdiplus::PointF cap[3] = {
            {cx, topY},
            {cx - halfW * 0.44f, topY + layerH * 0.44f},
            {cx + halfW * 0.44f, topY + layerH * 0.44f}
        };
        g.FillPolygon(&snowBrush, cap, 3);
    };

    drawLayer(baseY - 34.0f * scale, 9.0f * scale, 14.0f * scale);
    drawLayer(baseY - 25.0f * scale, 12.0f * scale, 14.0f * scale);
    drawLayer(baseY - 17.0f * scale, 15.0f * scale, 13.0f * scale);
}

void drawSnowman(Gdiplus::Graphics& g, float cx, float baseY, float waveAngle) {
    // Soft ground shadow
    Gdiplus::SolidBrush shadow(Gdiplus::Color(55, 15, 23, 42));
    g.FillEllipse(&shadow, cx - 22.0f, baseY - 4.0f, 44.0f, 9.0f);

    Gdiplus::SolidBrush snowBody(Gdiplus::Color(255, 248, 252, 255));
    Gdiplus::SolidBrush snowShade(Gdiplus::Color(70, 147, 197, 253));
    Gdiplus::Pen outline(Gdiplus::Color(150, 148, 184, 222), 1.1f);

    auto drawBall = [&](float yCenter, float r) {
        g.FillEllipse(&snowBody, cx - r, yCenter - r, r * 2.0f, r * 2.0f);
        g.FillEllipse(&snowShade, cx - r * 0.6f, yCenter - r * 0.3f, r * 1.5f, r * 1.25f);
        g.DrawEllipse(&outline, cx - r, yCenter - r, r * 2.0f, r * 2.0f);
    };

    // Bottom, Torso, Head
    drawBall(baseY - 15.0f, 18.0f);
    drawBall(baseY - 37.0f, 13.5f);
    drawBall(baseY - 56.0f, 10.5f);

    // Cheerful little twig arms (right arm waves gently!)
    Gdiplus::Pen twigPen(Gdiplus::Color(255, 120, 74, 46), 2.0f);
    twigPen.SetStartCap(Gdiplus::LineCapRound);
    twigPen.SetEndCap(Gdiplus::LineCapRound);
    float waveDy = std::sin(waveAngle) * 3.5f;
    g.DrawLine(&twigPen, cx - 12.0f, baseY - 38.0f, cx - 25.0f, baseY - 46.0f);
    g.DrawLine(&twigPen, cx - 22.0f, baseY - 44.0f, cx - 26.0f, baseY - 41.0f);
    g.DrawLine(&twigPen, cx + 12.0f, baseY - 38.0f, cx + 25.0f, baseY - 48.0f + waveDy);
    g.DrawLine(&twigPen, cx + 21.0f, baseY - 45.0f + waveDy * 0.7f, cx + 26.0f, baseY - 43.0f + waveDy);

    // Cozy Red Winter Scarf
    Gdiplus::Color scarfRed(255, 225, 29, 72);
    Gdiplus::Color scarfStripe(255, 254, 205, 211);
    fillRoundRect(g, cx - 10.5f, baseY - 48.5f, 21.0f, 5.5f, 2.5f, scarfRed);
    fillRoundRect(g, cx + 4.0f, baseY - 45.0f, 5.5f, 13.5f, 2.2f, scarfRed);
    Gdiplus::SolidBrush stripeBrush(scarfStripe);
    g.FillRectangle(&stripeBrush, cx + 4.5f, baseY - 36.0f, 4.5f, 2.0f);

    // Coal buttons on torso
    Gdiplus::SolidBrush coal(Gdiplus::Color(255, 30, 41, 59));
    g.FillEllipse(&coal, cx - 2.0f, baseY - 40.0f, 4.0f, 4.0f);
    g.FillEllipse(&coal, cx - 2.0f, baseY - 33.0f, 4.0f, 4.0f);

    // Rosy cheeks
    Gdiplus::SolidBrush cheek(Gdiplus::Color(115, 251, 113, 133));
    g.FillEllipse(&cheek, cx - 8.2f, baseY - 56.0f, 4.0f, 2.8f);
    g.FillEllipse(&cheek, cx + 4.2f, baseY - 56.0f, 4.0f, 2.8f);

    // Coal eyes + tiny white sparkle
    g.FillEllipse(&coal, cx - 4.8f, baseY - 60.0f, 3.0f, 3.0f);
    g.FillEllipse(&coal, cx + 1.8f, baseY - 60.0f, 3.0f, 3.0f);
    Gdiplus::SolidBrush eyeSpark(Gdiplus::Color(255, 255, 255, 255));
    g.FillEllipse(&eyeSpark, cx - 4.1f, baseY - 59.5f, 1.1f, 1.1f);
    g.FillEllipse(&eyeSpark, cx + 2.5f, baseY - 59.5f, 1.1f, 1.1f);

    // Cute Carrot Nose
    Gdiplus::SolidBrush carrot(Gdiplus::Color(255, 249, 115, 22));
    Gdiplus::PointF nose[3] = {
        {cx, baseY - 57.5f},
        {cx, baseY - 54.0f},
        {cx + 9.5f, baseY - 55.2f}
    };
    g.FillPolygon(&carrot, nose, 3);

    // Dotted coal smile
    for (int i = -2; i <= 2; ++i) {
        float sx = cx + i * 2.1f;
        float sy = baseY - 51.8f - (4 - i * i) * 0.28f;
        g.FillEllipse(&coal, sx - 0.9f, sy - 0.9f, 1.8f, 1.8f);
    }

    // Classic Black Top Hat with Red Ribbon
    Gdiplus::Color hatDark(255, 15, 23, 42);
    fillRoundRect(g, cx - 13.0f, baseY - 67.5f, 26.0f, 3.8f, 1.8f, hatDark);
    fillRoundRect(g, cx - 8.5f, baseY - 80.5f, 17.0f, 14.0f, 2.5f, hatDark);
    Gdiplus::SolidBrush ribbonBrush(scarfRed);
    g.FillRectangle(&ribbonBrush, cx - 8.5f, baseY - 70.2f, 17.0f, 2.8f);
}

void drawWinterHeaderScene(Gdiplus::Graphics& g, float w, float h, bool dark, float animTime,
                           const ThemePalette& p) {
    // 1. Winter Sky Gradient
    Gdiplus::RectF hdrRect(0.0f, 0.0f, w, h);
    Gdiplus::LinearGradientBrush skyBrush(hdrRect, p.headerTop, p.headerBottom,
                                          Gdiplus::LinearGradientModeHorizontal);
    g.FillRectangle(&skyBrush, hdrRect);

    // 2. Aurora Borealis Ribbons (Winter Night) or Soft Arctic Sun Glow (Icy Frost)
    if (dark) {
        float shift = std::sin(animTime * 0.6f) * 18.0f;
        Gdiplus::Pen aurora1(Gdiplus::Color(48, 45, 212, 191), 22.0f);
        aurora1.SetStartCap(Gdiplus::LineCapRound);
        aurora1.SetEndCap(Gdiplus::LineCapRound);
        g.DrawBezier(&aurora1, 70.0f, 18.0f, 190.0f + shift, -6.0f, 320.0f - shift, 54.0f, 470.0f, 12.0f);

        Gdiplus::Pen aurora2(Gdiplus::Color(36, 129, 140, 248), 18.0f);
        aurora2.SetStartCap(Gdiplus::LineCapRound);
        aurora2.SetEndCap(Gdiplus::LineCapRound);
        g.DrawBezier(&aurora2, 110.0f, 42.0f, 240.0f - shift, 6.0f, 380.0f + shift, 66.0f, 540.0f, 26.0f);

        // Twinkling tiny stars
        static constexpr float starCoords[10][2] = {
            {112, 14}, {184, 10}, {246, 20}, {305, 11}, {356, 56},
            {420, 62}, {468, 12}, {536, 54}, {162, 68}, {284, 65}
        };
        for (int i = 0; i < 10; ++i) {
            float tw = 0.45f + 0.55f * std::sin(animTime * 2.2f + static_cast<float>(i) * 1.3f);
            BYTE alpha = static_cast<BYTE>(tw * 180.0f);
            Gdiplus::SolidBrush sb(Gdiplus::Color(alpha, 224, 242, 254));
            float sz = (i % 3 == 0) ? 2.6f : 1.8f;
            g.FillEllipse(&sb, starCoords[i][0], starCoords[i][1], sz, sz);
        }
    } else {
        // Soft sunlit arctic mist glow
        Gdiplus::SolidBrush glow1(Gdiplus::Color(35, 186, 230, 253));
        g.FillEllipse(&glow1, 140.0f, -45.0f, 280.0f, 110.0f);
        Gdiplus::SolidBrush glow2(Gdiplus::Color(25, 255, 255, 255));
        g.FillEllipse(&glow2, 340.0f, -20.0f, 200.0f, 90.0f);
    }

    // 3. Distant snowy hill silhouette
    Gdiplus::SolidBrush backHillBrush(p.hillBack);
    g.FillEllipse(&backHillBrush, 240.0f, h - 28.0f, 380.0f, 60.0f);

    // 4. Pine trees on the right snowy slope
    drawPineTree(g, 468.0f, h - 6.0f, 0.72f, dark);
    drawPineTree(g, 496.0f, h - 4.0f, 0.92f, dark);
    drawPineTree(g, 526.0f, h - 5.0f, 0.68f, dark);

    // 5. Foreground snow hills
    Gdiplus::SolidBrush frontHillBrush(p.hillFront);
    g.FillEllipse(&frontHillBrush, -40.0f, h - 22.0f, 280.0f, 46.0f);
    g.FillEllipse(&frontHillBrush, 340.0f, h - 18.0f, 280.0f, 40.0f);
    g.FillRectangle(&frontHillBrush, 0.0f, h - 6.0f, w, 6.0f);

    // 6. Cute Vector Snowman in the top-left corner
    drawSnowman(g, 48.0f, h - 6.0f, animTime * 2.6f);
}

void enableDpiAwareness() {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        using SetProcessDPIAwareFn = BOOL(WINAPI*)();
        auto fn = reinterpret_cast<SetProcessDPIAwareFn>(
            reinterpret_cast<void*>(GetProcAddress(user32, "SetProcessDPIAware")));
        if (fn) {
            fn();
        }
    }
}

#endif // _WIN32

} // namespace

// ==============================================================================
// Constructor / Destructor
// ==============================================================================
TicTacToeGUI::TicTacToeGUI()
    : mode_(Mode::PlayerVsComputer),
      difficulty_(Difficulty::Hard),
      player1Symbol_('X'),
      player1Starts_(true),
      player1Turn_(true),
      roundOver_(false),
      aiThinking_(false),
      darkMode_(true),       // Start in gorgeous Winter Night theme!
      snowEnabled_(true),
      soundEnabled_(true),
      player1Wins_(0),
      player2Wins_(0),
      draws_(0),
      winningLine_{0, 0, 0},
      statusTone_(0),
      hoverCell_(0),
      hoverButtonId_(0),
      animTime_(0.0f),
      cellAnim_{1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f},
      winLineProgress_(0.0f)
#ifdef _WIN32
      , hwnd_(nullptr),
      dpiScale_(1.0f),
      trackingMouse_(false),
      winmmLib_(nullptr),
      playSoundFn_(nullptr)
#endif
{
    rebuildStrategy();
    initSnowflakes();
    initSounds();
    updateTurnStatus();
}

TicTacToeGUI::~TicTacToeGUI() {
#ifdef _WIN32
    if (playSoundFn_) {
        playSoundFn_(nullptr, nullptr, 0); // Stop any async sound before destroying buffers
    }
    if (winmmLib_) {
        FreeLibrary(winmmLib_);
        winmmLib_ = nullptr;
    }
#endif
}

// ==============================================================================
// Snowfall, Sparkles & Procedural Sound Initialization
// ==============================================================================
void TicTacToeGUI::initSnowflakes() {
    snowflakes_.clear();
    snowflakes_.reserve(44);
    std::mt19937 rng(20261205);
    std::uniform_real_distribution<float> xDist(0.0f, LOGICAL_W);
    std::uniform_real_distribution<float> yDist(0.0f, LOGICAL_H);
    std::uniform_real_distribution<float> rDist(1.4f, 4.0f);
    std::uniform_real_distribution<float> pDist(0.0f, 6.28318f);

    for (int i = 0; i < 44; ++i) {
        float r = rDist(rng);
        Snowflake s{};
        s.x = xDist(rng);
        s.y = yDist(rng);
        s.radius = r;
        s.speedY = 14.0f + r * 9.5f;
        s.driftAmp = 6.0f + r * 3.5f;
        s.driftFreq = 0.6f + (i % 5) * 0.18f;
        s.phase = pDist(rng);
        s.alpha = static_cast<uint8_t>(65 + static_cast<int>(r * 36.0f));
        snowflakes_.push_back(s);
    }
}

void TicTacToeGUI::spawnWinSparkles() {
    sparkles_.clear();
    if (winningLine_[0] == 0) return;

    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI_F);
    std::uniform_real_distribution<float> speedDist(35.0f, 130.0f);
    std::uniform_real_distribution<float> sizeDist(2.5f, 5.5f);

    for (int idx = 0; idx < 3; ++idx) {
        Rect r = getCellRect(winningLine_[idx]);
        float cx = r.x + r.w * 0.5f;
        float cy = r.y + r.h * 0.5f;
        for (int k = 0; k < 10; ++k) {
            float a = angleDist(rng);
            float sp = speedDist(rng);
            Sparkle spk{};
            spk.x = cx;
            spk.y = cy;
            spk.vx = std::cos(a) * sp;
            spk.vy = std::sin(a) * sp - 25.0f;
            spk.life = 1.0f;
            spk.size = sizeDist(rng);
            spk.colorKind = (k + idx) % 4;
            sparkles_.push_back(spk);
        }
    }
}

void TicTacToeGUI::updateAnimations(float dt) {
    animTime_ += dt;

    if (snowEnabled_) {
        for (auto& s : snowflakes_) {
            s.y += s.speedY * dt;
            if (s.y > LOGICAL_H + 8.0f) {
                s.y = -8.0f;
                s.x = std::fmod(s.x + 73.0f, LOGICAL_W);
            }
        }
    }

    for (float& prog : cellAnim_) {
        if (prog < 1.0f) {
            prog = std::min(1.0f, prog + dt * 4.8f);
        }
    }

    if (winningLine_[0] != 0 && winLineProgress_ < 1.0f) {
        winLineProgress_ = std::min(1.0f, winLineProgress_ + dt * 3.8f);
    }

    for (auto& sp : sparkles_) {
        sp.x += sp.vx * dt;
        sp.y += sp.vy * dt;
        sp.vy += 120.0f * dt; // Gentle gravity
        sp.life -= dt * 1.15f;
    }
    sparkles_.erase(
        std::remove_if(sparkles_.begin(), sparkles_.end(),
                       [](const Sparkle& sp) { return sp.life <= 0.0f; }),
        sparkles_.end());
}

void TicTacToeGUI::initSounds() {
    sndMoveX_ = buildToneWav({{659.25, 0.0, 0.14, 0.22}}); // E5 crisp icy chime
    sndMoveO_ = buildToneWav({{523.25, 0.0, 0.15, 0.22}}); // C5 warm chime
    sndClick_ = buildToneWav({{880.00, 0.0, 0.06, 0.12}}); // Soft UI tap
    sndDraw_  = buildToneWav({
        {440.00, 0.00, 0.16, 0.18},
        {392.00, 0.12, 0.22, 0.18}
    });
    sndWin_   = buildToneWav({
        {523.25, 0.00, 0.18, 0.20}, // C5
        {659.25, 0.10, 0.20, 0.20}, // E5
        {783.99, 0.20, 0.28, 0.22}, // G5
        {1046.50, 0.30, 0.36, 0.22} // C6 sparkle finish
    });

#ifdef _WIN32
    winmmLib_ = LoadLibraryW(L"winmm.dll");
    if (winmmLib_) {
        playSoundFn_ = reinterpret_cast<PlaySoundWFn>(
            reinterpret_cast<void*>(GetProcAddress(winmmLib_, "PlaySoundW")));
    }
#endif
}

void TicTacToeGUI::playWavBuffer(const std::vector<uint8_t>& wav) const {
#ifdef _WIN32
    if (!soundEnabled_ || !playSoundFn_ || wav.empty()) {
        return;
    }
    // SND_ASYNC (0x0001) | SND_NODEFAULT (0x0002) | SND_MEMORY (0x0004)
    constexpr DWORD FLAGS = 0x0001u | 0x0002u | 0x0004u;
    playSoundFn_(reinterpret_cast<LPCWSTR>(wav.data()), nullptr, FLAGS);
#else
    (void)wav;
#endif
}

// ==============================================================================
// Core Game State & OOP Strategy Delegation (Unchanged Core OOP Architecture)
// ==============================================================================
void TicTacToeGUI::rebuildStrategy() {
    switch (difficulty_) {
        case Difficulty::Easy:
            aiStrategy_ = std::make_unique<RandomStrategy>();
            break;
        case Difficulty::Medium:
            aiStrategy_ = std::make_unique<MediumStrategy>();
            break;
        case Difficulty::Hard:
            aiStrategy_ = std::make_unique<MinimaxStrategy>();
            break;
    }
}

void TicTacToeGUI::startNewRound() {
#ifdef _WIN32
    cancelAIMove();
#endif
    board_.reset();
    winningLine_ = {0, 0, 0};
    winLineProgress_ = 0.0f;
    cellAnim_.fill(1.0f);
    sparkles_.clear();
    roundOver_ = false;
    aiThinking_ = false;
    player1Turn_ = player1Starts_;
    updateTurnStatus();

    if (mode_ == Mode::PlayerVsComputer && !player1Turn_) {
#ifdef _WIN32
        scheduleAIMove();
#endif
    }
#ifdef _WIN32
    requestRepaint();
#endif
}

void TicTacToeGUI::resetScores() {
    player1Wins_ = 0;
    player2Wins_ = 0;
    draws_ = 0;
    startNewRound();
}

void TicTacToeGUI::updateTurnStatus() {
    char sym = currentTurnSymbol();
    std::wstring symStr(1, static_cast<wchar_t>(sym));
    statusTone_ = (sym == 'X') ? 0 : 1;

    if (mode_ == Mode::PlayerVsComputer) {
        if (player1Turn_) {
            statusText_ = L"Your Turn (" + symStr + L")  —  Click any tile";
        } else {
            statusText_ = L"Computer (" + symStr + L") is thinking...";
        }
    } else {
        if (player1Turn_) {
            statusText_ = L"Player 1's Turn (" + symStr + L")";
        } else {
            statusText_ = L"Player 2's Turn (" + symStr + L")";
        }
    }
}

void TicTacToeGUI::finishMoveCheck(bool movedByPlayer1) {
    char movedSym = movedByPlayer1 ? player1Symbol_ : player2Symbol();
    std::wstring symStr(1, static_cast<wchar_t>(movedSym));

    if (board_.checkWin(movedSym)) {
        roundOver_ = true;
        winningLine_ = board_.getWinningLine();
        winLineProgress_ = 0.0f;
        spawnWinSparkles();
        playWavBuffer(sndWin_);
        statusTone_ = 2;
        if (movedByPlayer1) {
            ++player1Wins_;
            statusText_ = (mode_ == Mode::PlayerVsComputer)
                              ? (L"You Win! (" + symStr + L")  —  Brilliant!")
                              : (L"Player 1 Wins! (" + symStr + L")");
        } else {
            ++player2Wins_;
            statusText_ = (mode_ == Mode::PlayerVsComputer)
                              ? (L"Computer Wins! (" + symStr + L")")
                              : (L"Player 2 Wins! (" + symStr + L")");
        }
        return;
    }

    if (board_.isDraw()) {
        roundOver_ = true;
        ++draws_;
        playWavBuffer(sndDraw_);
        statusTone_ = 3;
        statusText_ = L"It's a Draw! Well played.";
        return;
    }

    player1Turn_ = !player1Turn_;
    updateTurnStatus();
}

void TicTacToeGUI::handleCellClick(int cellNumber) {
    if (!isHumanTurn() || !board_.isValidMove(cellNumber)) {
        return;
    }

    bool p1Moved = player1Turn_;
    char sym = currentTurnSymbol();
    board_.placeMark(cellNumber, sym);
    cellAnim_[static_cast<size_t>(cellNumber - 1)] = 0.01f;
    playWavBuffer(sym == 'X' ? sndMoveX_ : sndMoveO_);
    finishMoveCheck(p1Moved);

    if (!roundOver_ && mode_ == Mode::PlayerVsComputer && !player1Turn_) {
#ifdef _WIN32
        scheduleAIMove();
#endif
    }
#ifdef _WIN32
    requestRepaint();
#endif
}

void TicTacToeGUI::executeComputerMove() {
    aiThinking_ = false;
    if (roundOver_ || mode_ != Mode::PlayerVsComputer || player1Turn_) {
        return;
    }

    int move = aiStrategy_->selectMove(board_, player2Symbol(), player1Symbol_);
    char aiSym = player2Symbol();
    board_.placeMark(move, aiSym);
    cellAnim_[static_cast<size_t>(move - 1)] = 0.01f;
    playWavBuffer(aiSym == 'X' ? sndMoveX_ : sndMoveO_);
    finishMoveCheck(false);
#ifdef _WIN32
    requestRepaint();
#endif
}

// ==============================================================================
// Layout & Hit-Testing Geometry (Logical 560 x 800 coordinates)
// ==============================================================================
TicTacToeGUI::Rect TicTacToeGUI::getCellRect(int cellNumber) {
    int idx = cellNumber - 1;
    int r = idx / 3;
    int c = idx % 3;
    constexpr float boardX = 127.0f;
    constexpr float boardY = 329.0f;
    constexpr float cellSize = 94.0f;
    constexpr float gap = 12.0f;
    return {boardX + c * (cellSize + gap), boardY + r * (cellSize + gap), cellSize, cellSize};
}

TicTacToeGUI::Rect TicTacToeGUI::getButtonRect(int buttonId) const {
    switch (buttonId) {
        // Header Top-Right Pills
        case BTN_SNOW:        return {344.0f, 18.0f, 62.0f, 30.0f};
        case BTN_SOUND:       return {412.0f, 18.0f, 62.0f, 30.0f};
        case BTN_THEME:       return {480.0f, 18.0f, 62.0f, 30.0f};

        // Settings Card (x=20, y=116, w=520, h=134)
        case BTN_MODE_PVP:    return {124.0f, 128.0f, 196.0f, 30.0f};
        case BTN_MODE_PVC:    return {328.0f, 128.0f, 196.0f, 30.0f};

        case BTN_DIFF_EASY:   return {124.0f, 167.0f, 122.0f, 30.0f};
        case BTN_DIFF_MEDIUM: return {254.0f, 167.0f, 124.0f, 30.0f};
        case BTN_DIFF_HARD:   return {386.0f, 167.0f, 138.0f, 30.0f};

        case BTN_SYM_X:       return {124.0f, 206.0f, 54.0f, 30.0f};
        case BTN_SYM_O:       return {186.0f, 206.0f, 54.0f, 30.0f};
        case BTN_FIRST_P1:    return {328.0f, 206.0f, 94.0f, 30.0f};
        case BTN_FIRST_P2:    return {430.0f, 206.0f, 94.0f, 30.0f};

        // Bottom Action Buttons
        case BTN_NEW_ROUND:   return {84.0f, 744.0f, 188.0f, 42.0f};
        case BTN_RESET_SCORE: return {288.0f, 744.0f, 188.0f, 42.0f};
        default:              return {0.0f, 0.0f, 0.0f, 0.0f};
    }
}

int TicTacToeGUI::hitTestCell(float lx, float ly) const {
    for (int cell = 1; cell <= 9; ++cell) {
        if (getCellRect(cell).contains(lx, ly)) {
            return cell;
        }
    }
    return 0;
}

int TicTacToeGUI::hitTestButton(float lx, float ly) const {
    for (int id = 1; id <= BTN_COUNT; ++id) {
        if (mode_ == Mode::PlayerVsPlayer &&
            (id == BTN_DIFF_EASY || id == BTN_DIFF_MEDIUM || id == BTN_DIFF_HARD)) {
            continue;
        }
        if (getButtonRect(id).contains(lx, ly)) {
            return id;
        }
    }
    return 0;
}

// ==============================================================================
// Win32 + GDI+ Platform Implementation
// ==============================================================================
#ifdef _WIN32

void TicTacToeGUI::applyWindowTheme() {
    if (!hwnd_) return;
    HMODULE dwm = LoadLibraryW(L"dwmapi.dll");
    if (dwm) {
        using DwmSetWindowAttributeFn = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
        auto fn = reinterpret_cast<DwmSetWindowAttributeFn>(
            reinterpret_cast<void*>(GetProcAddress(dwm, "DwmSetWindowAttribute")));
        if (fn) {
            BOOL useDark = darkMode_ ? TRUE : FALSE;
            // Windows 11 / Windows 10 20H1+ (20) and older Win10 (19)
            constexpr DWORD DWMWA_USE_IMMERSIVE_DARK_MODE_NEW = 20;
            constexpr DWORD DWMWA_USE_IMMERSIVE_DARK_MODE_OLD = 19;
            if (fn(hwnd_, DWMWA_USE_IMMERSIVE_DARK_MODE_NEW, &useDark, sizeof(useDark)) != 0) {
                fn(hwnd_, DWMWA_USE_IMMERSIVE_DARK_MODE_OLD, &useDark, sizeof(useDark));
            }
        }
        FreeLibrary(dwm);
    }
}

void TicTacToeGUI::scheduleAIMove() {
    aiThinking_ = true;
    updateTurnStatus();
    if (hwnd_) {
        SetTimer(hwnd_, AI_TIMER_ID, 320, nullptr);
    }
}

void TicTacToeGUI::cancelAIMove() {
    if (hwnd_ && aiThinking_) {
        KillTimer(hwnd_, AI_TIMER_ID);
    }
    aiThinking_ = false;
}

void TicTacToeGUI::requestRepaint() {
    if (hwnd_) {
        InvalidateRect(hwnd_, nullptr, FALSE);
    }
}

void TicTacToeGUI::handleButtonClick(int buttonId) {
    playWavBuffer(sndClick_);
    switch (buttonId) {
        case BTN_SNOW:
            snowEnabled_ = !snowEnabled_;
            requestRepaint();
            break;
        case BTN_SOUND:
            soundEnabled_ = !soundEnabled_;
            if (soundEnabled_) playWavBuffer(sndClick_);
            requestRepaint();
            break;
        case BTN_THEME:
            darkMode_ = !darkMode_;
            applyWindowTheme();
            requestRepaint();
            break;
        case BTN_MODE_PVP:
            if (mode_ != Mode::PlayerVsPlayer) {
                mode_ = Mode::PlayerVsPlayer;
                resetScores();
            }
            break;
        case BTN_MODE_PVC:
            if (mode_ != Mode::PlayerVsComputer) {
                mode_ = Mode::PlayerVsComputer;
                resetScores();
            }
            break;
        case BTN_DIFF_EASY:
            if (difficulty_ != Difficulty::Easy) {
                difficulty_ = Difficulty::Easy;
                rebuildStrategy();
                startNewRound();
            }
            break;
        case BTN_DIFF_MEDIUM:
            if (difficulty_ != Difficulty::Medium) {
                difficulty_ = Difficulty::Medium;
                rebuildStrategy();
                startNewRound();
            }
            break;
        case BTN_DIFF_HARD:
            if (difficulty_ != Difficulty::Hard) {
                difficulty_ = Difficulty::Hard;
                rebuildStrategy();
                startNewRound();
            }
            break;
        case BTN_SYM_X:
            if (player1Symbol_ != 'X') {
                player1Symbol_ = 'X';
                startNewRound();
            }
            break;
        case BTN_SYM_O:
            if (player1Symbol_ != 'O') {
                player1Symbol_ = 'O';
                startNewRound();
            }
            break;
        case BTN_FIRST_P1:
            if (!player1Starts_) {
                player1Starts_ = true;
                startNewRound();
            }
            break;
        case BTN_FIRST_P2:
            if (player1Starts_) {
                player1Starts_ = false;
                startNewRound();
            }
            break;
        case BTN_NEW_ROUND:
            startNewRound();
            break;
        case BTN_RESET_SCORE:
            resetScores();
            break;
        default:
            break;
    }
}

void TicTacToeGUI::render(Gdiplus::Graphics& g) const {
    const ThemePalette p = getPalette(darkMode_);

    // 1. Winter Sky-to-Frost Gradient Background
    {
        Gdiplus::RectF bgRect(0.0f, 0.0f, LOGICAL_W, LOGICAL_H);
        Gdiplus::LinearGradientBrush bgBrush(bgRect, p.bgTop, p.bgBottom,
                                             Gdiplus::LinearGradientModeVertical);
        g.FillRectangle(&bgBrush, bgRect);
    }

    // 2. Background Layer Snowflakes (drift softly behind frosted cards)
    if (snowEnabled_) {
        for (size_t i = 0; i < snowflakes_.size(); ++i) {
            if (i % 3 == 0) continue; // Keep 1/3 for subtle foreground depth
            const auto& s = snowflakes_[i];
            float sx = s.x + std::sin(animTime_ * s.driftFreq + s.phase) * s.driftAmp;
            BYTE alpha = darkMode_ ? s.alpha : static_cast<BYTE>(std::min<int>(220, s.alpha + 40));
            Gdiplus::SolidBrush sb(Gdiplus::Color(alpha, p.snowColor.GetR(), p.snowColor.GetG(), p.snowColor.GetB()));
            g.FillEllipse(&sb, sx - s.radius, s.y - s.radius, s.radius * 2.0f, s.radius * 2.0f);
        }
    }

    // 3. Winter Illustrated Header Banner (Snowman + Aurora + Pine Trees + Controls)
    drawWinterHeaderScene(g, LOGICAL_W, 104.0f, darkMode_, animTime_, p);

    drawCenteredText(g, L"TIC-TAC-TOE (X-O)", 90.0f, 14.0f, 248.0f, 28.0f,
                     21.0f, Gdiplus::FontStyleBold, Gdiplus::Color(255, 255, 255, 255),
                     Gdiplus::StringAlignmentNear);
    drawCenteredText(g, L"Winter Edition  •  C++17 OOP & Minimax AI", 90.0f, 43.0f, 260.0f, 20.0f,
                     11.5f, Gdiplus::FontStyleRegular, Gdiplus::Color(225, 224, 242, 254),
                     Gdiplus::StringAlignmentNear);

    auto drawHeaderPill = [&](int id, const std::wstring& label, bool active) {
        Rect r = getButtonRect(id);
        Gdiplus::Color fill = active
                                  ? Gdiplus::Color(85, 56, 189, 248)
                                  : Gdiplus::Color(38, 255, 255, 255);
        if (hoverButtonId_ == id) {
            fill = Gdiplus::Color(115, 56, 189, 248);
        }
        Gdiplus::Color bdr = active
                                 ? Gdiplus::Color(180, 186, 230, 253)
                                 : Gdiplus::Color(100, 255, 255, 255);
        drawRoundRect(g, r.x, r.y, r.w, r.h, 15.0f, fill, bdr, 1.1f);
        drawCenteredText(g, label, r.x, r.y, r.w, r.h, 11.5f, Gdiplus::FontStyleBold,
                         Gdiplus::Color(255, 255, 255, 255));
    };

    drawHeaderPill(BTN_SNOW,  snowEnabled_  ? L"Snow"  : L"No Snow", snowEnabled_);
    drawHeaderPill(BTN_SOUND, soundEnabled_ ? L"Sound" : L"Muted",   soundEnabled_);
    drawHeaderPill(BTN_THEME, darkMode_     ? L"Frost" : L"Night",   false);

    // 4. Frosted Settings Card
    drawElevatedCard(g, 20.0f, 116.0f, 520.0f, 134.0f, 16.0f, p);

    drawCenteredText(g, L"Game Mode", 34.0f, 128.0f, 84.0f, 30.0f, 12.5f,
                     Gdiplus::FontStyleBold, p.textMuted, Gdiplus::StringAlignmentNear);
    drawCenteredText(g, L"Difficulty", 34.0f, 167.0f, 84.0f, 30.0f, 12.5f,
                     Gdiplus::FontStyleBold, p.textMuted, Gdiplus::StringAlignmentNear);
    drawCenteredText(g, (mode_ == Mode::PlayerVsComputer) ? L"Your Mark" : L"P1 Mark",
                     34.0f, 206.0f, 84.0f, 30.0f, 12.5f,
                     Gdiplus::FontStyleBold, p.textMuted, Gdiplus::StringAlignmentNear);
    drawCenteredText(g, L"First Turn", 250.0f, 206.0f, 72.0f, 30.0f, 12.0f,
                     Gdiplus::FontStyleBold, p.textMuted, Gdiplus::StringAlignmentNear);

    auto drawPill = [&](int id, const std::wstring& label, bool active, bool disabled = false,
                        Gdiplus::Color activeColor = Gdiplus::Color(0, 0, 0, 0)) {
        Rect r = getButtonRect(id);
        Gdiplus::Color fill = p.pillBg;
        Gdiplus::Color txt = p.textPrimary;
        Gdiplus::Color bdr = p.cardBorder;
        if (disabled) {
            txt = Gdiplus::Color(105, p.textMuted.GetR(), p.textMuted.GetG(), p.textMuted.GetB());
        } else if (active) {
            fill = (activeColor.GetA() > 0) ? activeColor : p.pillActiveBg;
            txt = p.pillActiveText;
            bdr = fill;
        } else if (hoverButtonId_ == id) {
            fill = p.pillHoverBg;
            bdr = p.xColor;
        }
        drawRoundRect(g, r.x, r.y, r.w, r.h, 9.0f, fill, bdr, 1.2f);
        drawCenteredText(g, label, r.x, r.y, r.w, r.h, 12.5f, Gdiplus::FontStyleBold, txt);
    };

    drawPill(BTN_MODE_PVP, L"Player vs Player", mode_ == Mode::PlayerVsPlayer);
    drawPill(BTN_MODE_PVC, L"Player vs Computer", mode_ == Mode::PlayerVsComputer);

    bool diffDisabled = (mode_ == Mode::PlayerVsPlayer);
    drawPill(BTN_DIFF_EASY,   L"Easy",           difficulty_ == Difficulty::Easy,   diffDisabled);
    drawPill(BTN_DIFF_MEDIUM, L"Medium",         difficulty_ == Difficulty::Medium, diffDisabled);
    drawPill(BTN_DIFF_HARD,   L"Hard (Minimax)", difficulty_ == Difficulty::Hard,   diffDisabled);

    drawPill(BTN_SYM_X, L"X", player1Symbol_ == 'X', false, p.xColor);
    drawPill(BTN_SYM_O, L"O", player1Symbol_ == 'O', false, p.oColor);

    drawPill(BTN_FIRST_P1, (mode_ == Mode::PlayerVsComputer) ? L"You" : L"Player 1", player1Starts_);
    drawPill(BTN_FIRST_P2, (mode_ == Mode::PlayerVsComputer) ? L"Computer" : L"Player 2", !player1Starts_);

    // 5. Status Banner
    {
        Gdiplus::Color stBg = p.cardBg;
        Gdiplus::Color stBorder = p.cardBorder;
        Gdiplus::Color stText = p.textPrimary;

        if (statusTone_ == 0) {
            stBg = darkMode_ ? Gdiplus::Color(225, 16, 36, 74) : Gdiplus::Color(245, 224, 242, 254);
            stBorder = p.xColor;
            stText = p.xColor;
        } else if (statusTone_ == 1) {
            stBg = darkMode_ ? Gdiplus::Color(225, 68, 16, 32) : Gdiplus::Color(245, 255, 228, 230);
            stBorder = p.oColor;
            stText = p.oColor;
        } else if (statusTone_ == 2) {
            stBg = p.cellWinBg;
            stBorder = p.cellWinBorder;
            stText = p.winLineColor;
        } else if (statusTone_ == 3) {
            stBg = darkMode_ ? Gdiplus::Color(225, 66, 38, 10) : Gdiplus::Color(245, 254, 243, 199);
            stBorder = p.drawColor;
            stText = p.drawColor;
        }

        fillRoundRect(g, 20.0f, 265.0f, 520.0f, 40.0f, 12.0f, p.shadowColor);
        drawRoundRect(g, 20.0f, 262.0f, 520.0f, 40.0f, 12.0f, stBg, stBorder, 1.6f);
        drawCenteredText(g, statusText_, 20.0f, 262.0f, 520.0f, 40.0f, 14.5f, Gdiplus::FontStyleBold, stText);
    }

    // 6. Elevated Frosted 3x3 Board Card
    drawElevatedCard(g, 112.0f, 314.0f, 336.0f, 336.0f, 20.0f, p);

    auto isWinningCell = [&](int cell) {
        return winningLine_[0] == cell || winningLine_[1] == cell || winningLine_[2] == cell;
    };

    for (int cell = 1; cell <= 9; ++cell) {
        Rect r = getCellRect(cell);
        char val = board_.getCellByNumber(cell);
        bool winCell = isWinningCell(cell);
        bool isHover = (hoverCell_ == cell && val == Board::EMPTY && isHumanTurn());

        // Soft tile elevation in light mode
        if (!darkMode_) {
            fillRoundRect(g, r.x, r.y + 2.0f, r.w, r.h, 14.0f, Gdiplus::Color(24, 15, 41, 78));
        }

        Gdiplus::Color fill = winCell ? p.cellWinBg : (isHover ? p.cellHoverBg : p.cellBg);
        Gdiplus::Color bdr  = winCell ? p.cellWinBorder : (isHover ? p.xColor : p.cellBorder);
        drawRoundRect(g, r.x, r.y, r.w, r.h, 14.0f, fill, bdr, winCell ? 2.4f : 1.6f);

        float scale = easeOutBack(cellAnim_[static_cast<size_t>(cell - 1)]);
        if (val == 'X') {
            drawSymbolX(g, r.x, r.y, r.w, r.h, p.xColor, p.xGlow, 7.8f, scale);
        } else if (val == 'O') {
            drawSymbolO(g, r.x, r.y, r.w, r.h, p.oColor, p.oGlow, 7.8f, scale);
        } else if (isHover) {
            if (currentTurnSymbol() == 'X') {
                drawSymbolX(g, r.x, r.y, r.w, r.h, p.xGhost, Gdiplus::Color(0, 0, 0, 0), 5.5f, 0.92f);
            } else {
                drawSymbolO(g, r.x, r.y, r.w, r.h, p.oGhost, Gdiplus::Color(0, 0, 0, 0), 5.5f, 0.92f);
            }
        }
    }

    // Animated Glowing Winning Line Sweep
    if (winningLine_[0] != 0) {
        Rect r1 = getCellRect(winningLine_[0]);
        Rect r3 = getCellRect(winningLine_[2]);
        float x1 = r1.x + r1.w * 0.5f;
        float y1 = r1.y + r1.h * 0.5f;
        float x2 = r3.x + r3.w * 0.5f;
        float y2 = r3.y + r3.h * 0.5f;

        float t = std::min(1.0f, winLineProgress_);
        float cx2 = x1 + (x2 - x1) * t;
        float cy2 = y1 + (y2 - y1) * t;

        Gdiplus::Pen glowPen(Gdiplus::Color(105, p.winLineColor.GetR(), p.winLineColor.GetG(), p.winLineColor.GetB()), 16.0f);
        glowPen.SetStartCap(Gdiplus::LineCapRound);
        glowPen.SetEndCap(Gdiplus::LineCapRound);
        g.DrawLine(&glowPen, x1, y1, cx2, cy2);

        Gdiplus::Pen corePen(p.winLineColor, 6.5f);
        corePen.SetStartCap(Gdiplus::LineCapRound);
        corePen.SetEndCap(Gdiplus::LineCapRound);
        g.DrawLine(&corePen, x1, y1, cx2, cy2);
    }

    // Celebration Sparkles on Win
    for (const auto& sp : sparkles_) {
        BYTE a = static_cast<BYTE>(std::max(0.0f, std::min(1.0f, sp.life)) * 255.0f);
        Gdiplus::Color c(a, 255, 255, 255);
        if (sp.colorKind == 0) c = Gdiplus::Color(a, 52, 211, 153);
        else if (sp.colorKind == 1) c = Gdiplus::Color(a, 56, 189, 248);
        else if (sp.colorKind == 2) c = Gdiplus::Color(a, 251, 191, 36);
        Gdiplus::SolidBrush sb(c);
        g.FillEllipse(&sb, sp.x - sp.size * 0.5f, sp.y - sp.size * 0.5f, sp.size, sp.size);
    }

    // 7. Frosted Scoreboard Cards (Symbol-matched accent colors!)
    auto drawScoreCard = [&](float x, float w, const std::wstring& title, int value, const Gdiplus::Color& accent) {
        drawElevatedCard(g, x, 664.0f, w, 68.0f, 14.0f, p);
        fillRoundRect(g, x + 16.0f, 664.0f, w - 32.0f, 4.5f, 2.2f, accent);
        drawCenteredText(g, title, x, 673.0f, w, 20.0f, 12.0f, Gdiplus::FontStyleBold, p.textMuted);
        drawCenteredText(g, std::to_wstring(value), x, 693.0f, w, 34.0f, 25.0f, Gdiplus::FontStyleBold, accent);
    };

    std::wstring p1Label = (mode_ == Mode::PlayerVsComputer ? L"You (" : L"Player 1 (")
                         + std::wstring(1, static_cast<wchar_t>(player1Symbol_)) + L")";
    std::wstring p2Label = (mode_ == Mode::PlayerVsComputer ? L"Computer (" : L"Player 2 (")
                         + std::wstring(1, static_cast<wchar_t>(player2Symbol())) + L")";

    Gdiplus::Color p1Color = (player1Symbol_ == 'X') ? p.xColor : p.oColor;
    Gdiplus::Color p2Color = (player2Symbol() == 'X') ? p.xColor : p.oColor;

    drawScoreCard(20.0f,  164.0f, p1Label, player1Wins_, p1Color);
    drawScoreCard(198.0f, 164.0f, L"Draws", draws_, p.drawColor);
    drawScoreCard(376.0f, 164.0f, p2Label, player2Wins_, p2Color);

    // 8. Bottom Action Buttons
    {
        Rect nr = getButtonRect(BTN_NEW_ROUND);
        fillRoundRect(g, nr.x, nr.y + 3.0f, nr.w, nr.h, 12.0f, p.shadowColor);
        if (hoverButtonId_ == BTN_NEW_ROUND) {
            drawGradientButton(g, nr.x, nr.y, nr.w, nr.h, 12.0f, p.primaryBtnHoverTop, p.primaryBtnHoverBottom);
        } else {
            drawGradientButton(g, nr.x, nr.y, nr.w, nr.h, 12.0f, p.primaryBtnTop, p.primaryBtnBottom);
        }
        drawCenteredText(g, L"New Round", nr.x, nr.y, nr.w, nr.h,
                         14.5f, Gdiplus::FontStyleBold, Gdiplus::Color(255, 255, 255, 255));

        Rect rs = getButtonRect(BTN_RESET_SCORE);
        fillRoundRect(g, rs.x, rs.y + 3.0f, rs.w, rs.h, 12.0f, p.shadowColor);
        Gdiplus::Color rsFill = (hoverButtonId_ == BTN_RESET_SCORE) ? p.secondaryBtnHover : p.secondaryBtnBg;
        drawRoundRect(g, rs.x, rs.y, rs.w, rs.h, 12.0f, rsFill, p.secondaryBtnBorder, 1.5f);
        drawCenteredText(g, L"Reset Score", rs.x, rs.y, rs.w, rs.h,
                         14.5f, Gdiplus::FontStyleBold, p.textPrimary);
    }

    // 9. Subtle Foreground Snowflakes (soft winter depth across header & edges)
    if (snowEnabled_) {
        for (size_t i = 0; i < snowflakes_.size(); i += 3) {
            const auto& s = snowflakes_[i];
            float sx = s.x + std::sin(animTime_ * s.driftFreq + s.phase) * s.driftAmp;
            // Keep foreground flakes soft so they never obscure tiles
            BYTE alpha = static_cast<BYTE>(s.alpha * 0.55f);
            Gdiplus::SolidBrush sb(Gdiplus::Color(alpha, p.snowColor.GetR(), p.snowColor.GetG(), p.snowColor.GetB()));
            g.FillEllipse(&sb, sx - s.radius, s.y - s.radius, s.radius * 2.0f, s.radius * 2.0f);
        }
    }
}

LRESULT CALLBACK TicTacToeGUI::windowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    TicTacToeGUI* self = nullptr;
    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        self = static_cast<TicTacToeGUI*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        self->hwnd_ = hwnd;
    } else {
        self = reinterpret_cast<TicTacToeGUI*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }

    if (self) {
        return self->handleMessage(msg, wParam, lParam);
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT TicTacToeGUI::handleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1; // Double-buffered WM_PAINT eliminates flicker

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd_, &ps);
            RECT rc;
            GetClientRect(hwnd_, &rc);
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;

            if (w > 0 && h > 0) {
                HDC memDC = CreateCompatibleDC(hdc);
                HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
                auto oldBmp = static_cast<HBITMAP>(SelectObject(memDC, memBmp));

                {
                    Gdiplus::Graphics g(memDC);
                    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                    g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
                    g.ScaleTransform(dpiScale_, dpiScale_);
                    render(g);
                }

                BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                SelectObject(memDC, oldBmp);
                DeleteObject(memBmp);
                DeleteDC(memDC);
            }

            EndPaint(hwnd_, &ps);
            return 0;
        }

        case WM_MOUSEMOVE: {
            if (!trackingMouse_) {
                TRACKMOUSEEVENT tme{};
                tme.cbSize = sizeof(TRACKMOUSEEVENT);
                tme.dwFlags = TME_LEAVE;
                tme.hwndTrack = hwnd_;
                TrackMouseEvent(&tme);
                trackingMouse_ = true;
            }

            float lx = static_cast<float>(GET_X_LPARAM(lParam)) / dpiScale_;
            float ly = static_cast<float>(GET_Y_LPARAM(lParam)) / dpiScale_;

            int newCell = hitTestCell(lx, ly);
            int newBtn  = hitTestButton(lx, ly);
            if (newCell != hoverCell_ || newBtn != hoverButtonId_) {
                hoverCell_ = newCell;
                hoverButtonId_ = newBtn;
                requestRepaint();
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            trackingMouse_ = false;
            if (hoverCell_ != 0 || hoverButtonId_ != 0) {
                hoverCell_ = 0;
                hoverButtonId_ = 0;
                requestRepaint();
            }
            return 0;

        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                bool interactive = (hoverButtonId_ != 0) ||
                                   (hoverCell_ != 0 && isHumanTurn() && board_.isValidMove(hoverCell_));
                SetCursor(LoadCursorW(nullptr, interactive ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;

        case WM_LBUTTONDOWN: {
            float lx = static_cast<float>(GET_X_LPARAM(lParam)) / dpiScale_;
            float ly = static_cast<float>(GET_Y_LPARAM(lParam)) / dpiScale_;

            int btn = hitTestButton(lx, ly);
            if (btn != 0) {
                handleButtonClick(btn);
                return 0;
            }

            int cell = hitTestCell(lx, ly);
            if (cell != 0) {
                handleCellClick(cell);
                return 0;
            }
            return 0;
        }

        case WM_KEYDOWN: {
            if (wParam >= '1' && wParam <= '9') {
                handleCellClick(static_cast<int>(wParam - '0'));
                return 0;
            }
            if (wParam >= VK_NUMPAD1 && wParam <= VK_NUMPAD9) {
                handleCellClick(static_cast<int>(wParam - VK_NUMPAD0));
                return 0;
            }
            if (wParam == 'R') {
                startNewRound();
                return 0;
            }
            if (wParam == 'T') {
                darkMode_ = !darkMode_;
                applyWindowTheme();
                requestRepaint();
                return 0;
            }
            if (wParam == 'S') {
                snowEnabled_ = !snowEnabled_;
                requestRepaint();
                return 0;
            }
            if (wParam == 'M') {
                soundEnabled_ = !soundEnabled_;
                requestRepaint();
                return 0;
            }
            return 0;
        }

        case WM_TIMER:
            if (wParam == AI_TIMER_ID) {
                KillTimer(hwnd_, AI_TIMER_ID);
                executeComputerMove();
                return 0;
            }
            if (wParam == ANIM_TIMER_ID) {
                updateAnimations(0.030f);
                requestRepaint();
                return 0;
            }
            break;

        case WM_DESTROY:
            cancelAIMove();
            KillTimer(hwnd_, ANIM_TIMER_ID);
            PostQuitMessage(0);
            return 0;

        default:
            break;
    }

    return DefWindowProcW(hwnd_, msg, wParam, lParam);
}

int TicTacToeGUI::run() {
    enableDpiAwareness();

    HDC screenDC = GetDC(nullptr);
    int dpi = screenDC ? GetDeviceCaps(screenDC, LOGPIXELSX) : 96;
    if (screenDC) {
        ReleaseDC(nullptr, screenDC);
    }
    dpiScale_ = (dpi > 0) ? (static_cast<float>(dpi) / 96.0f) : 1.0f;

    Gdiplus::GdiplusStartupInput startupInput;
    ULONG_PTR gdiplusToken = 0;
    if (Gdiplus::GdiplusStartup(&gdiplusToken, &startupInput, nullptr) != Gdiplus::Ok) {
        return 1;
    }

    HINSTANCE hInstance = GetModuleHandleW(nullptr);
    const wchar_t* CLASS_NAME = L"TicTacToeOOPWinterWindowClass";

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = TicTacToeGUI::windowProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = CLASS_NAME;

    RegisterClassExW(&wc);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rect{0, 0, static_cast<LONG>(std::lround(LOGICAL_W * dpiScale_)),
              static_cast<LONG>(std::lround(LOGICAL_H * dpiScale_))};
    AdjustWindowRectEx(&rect, style, FALSE, 0);

    int winW = rect.right - rect.left;
    int winH = rect.bottom - rect.top;
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int posX = (screenW > winW) ? (screenW - winW) / 2 : 40;
    int posY = (screenH > winH) ? (screenH - winH) / 2 : 20;

    hwnd_ = CreateWindowExW(
        0, CLASS_NAME, L"Tic-Tac-Toe (X-O)  |  Winter Edition (C++17 OOP)",
        style, posX, posY, winW, winH,
        nullptr, nullptr, hInstance, this);

    if (!hwnd_) {
        Gdiplus::GdiplusShutdown(gdiplusToken);
        return 1;
    }

    applyWindowTheme();
    SetTimer(hwnd_, ANIM_TIMER_ID, 30, nullptr); // ~33 FPS silky winter animations

    ShowWindow(hwnd_, SW_SHOW);
    UpdateWindow(hwnd_);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    Gdiplus::GdiplusShutdown(gdiplusToken);
    return static_cast<int>(msg.wParam);
}

#else

int TicTacToeGUI::run() {
    return 0;
}

#endif // _WIN32

} // namespace TicTacToe
