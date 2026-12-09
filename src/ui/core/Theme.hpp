#pragma once

#include <Geode/cocos/include/cocos2d.h>
#include <Geode/loader/Mod.hpp>
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

namespace lazer {

// osu!'s OverlayColourProvider (Purple scheme, hue 255): colours are HSL
// with fixed saturation / lightness per role.
namespace theme {
    // Synthwave palette: deep indigo night, glass panels and neon accents.
    // Kept under the old names so every screen picks the new scheme up at once.
    inline cocos2d::ccColor4B BACKGROUND4 {15, 18, 32, 255};      // glass panel
    inline cocos2d::ccColor4B BACKGROUND5 {10, 11, 22, 255};      // page background
    inline cocos2d::ccColor4B BACKGROUND6 {6, 7, 14, 255};        // deepest background
    inline cocos2d::ccColor4B DARK3 {30, 36, 64, 255};            // raised control
    inline cocos2d::ccColor4B COLOUR3 {124, 58, 237, 255};        // electric violet fill
    inline cocos2d::ccColor4B HIGHLIGHT1 {34, 231, 245, 255};     // accent highlight (recoloured by "accent")
    constexpr cocos2d::ccColor3B CONTENT1 {234, 242, 255};
    constexpr cocos2d::ccColor3B CONTENT2 {199, 211, 240};
    constexpr cocos2d::ccColor3B LIGHT1 {160, 180, 220};
    constexpr cocos2d::ccColor3B FOREGROUND1 {122, 134, 170};
    inline cocos2d::ccColor4B BACKGROUND1 {70, 80, 115, 255};
    inline cocos2d::ccColor4B BACKGROUND2 {52, 60, 90, 255};
    inline cocos2d::ccColor4B BACKGROUND3 {40, 47, 74, 255};
    constexpr cocos2d::ccColor4B DARK2 {28, 34, 58, 255};
    constexpr cocos2d::ccColor4B DARK4 {20, 24, 42, 255};
    constexpr cocos2d::ccColor4B LIGHT3 {190, 160, 255, 255};
    constexpr cocos2d::ccColor4B LIGHT4 {124, 92, 220, 255};
    // Colour4.Darken(x) divides by 1 + x.
    inline cocos2d::ccColor4B BACKGROUND4_DARK {12, 15, 27, 255};  // form controls
    inline cocos2d::ccColor4B HIGHLIGHT1_DARK {24, 190, 205, 255};
    constexpr cocos2d::ccColor4B ORANGE1 {255, 200, 87, 255};
    constexpr cocos2d::ccColor4B RED1 {255, 77, 109, 255};
    inline cocos2d::ccColor4B PINK3 {255, 63, 164, 255};

    // Synthwave-specific tokens. The whole set is reset by applyAccent(), so
    // switching back from the GD preset restores the synthwave glass.
    inline cocos2d::ccColor4B GLASS {15, 18, 32, 217};
    inline cocos2d::ccColor4B GLASS_ELEVATED {22, 27, 46, 232};
    inline cocos2d::ccColor4B GLASS_DEEP {9, 11, 22, 240};
    inline cocos2d::ccColor4B GLASS_BORDER {129, 222, 255, 64};
    inline cocos2d::ccColor4B NEON_CYAN {34, 231, 245, 255};
    inline cocos2d::ccColor4B NEON_MAGENTA {255, 63, 164, 255};
    inline cocos2d::ccColor4B NEON_VIOLET {124, 58, 237, 255};
    inline cocos2d::ccColor4B NEON_GREEN {57, 255, 154, 255};

    // The HUD's plates (RoundedBox::plate): deep navy glass, brighter at the
    // top, bevelled corners and a bright cyan outline, with gold for headings,
    // tab trim and the level name.
    inline cocos2d::ccColor4B PLATE_TOP {19, 37, 59, 240};
    inline cocos2d::ccColor4B PLATE_BOTTOM {8, 16, 30, 246};
    inline cocos2d::ccColor4B PLATE_EDGE {96, 226, 255, 210};
    inline cocos2d::ccColor4B GOLD {255, 201, 71, 255};
    inline cocos2d::ccColor4B GOLD_DEEP {196, 132, 24, 255};
    // The big action buttons: resume green, restart gold, practice cyan, quit red.
    inline cocos2d::ccColor4B ACTION_GREEN {56, 194, 108, 255};
    inline cocos2d::ccColor4B ACTION_GOLD {226, 165, 42, 255};
    inline cocos2d::ccColor4B ACTION_BLUE {48, 176, 232, 255};
    inline cocos2d::ccColor4B ACTION_RED {214, 63, 68, 255};
    inline cocos2d::ccColor4B ACTION_VIOLET {139, 92, 246, 255};
    constexpr cocos2d::ccColor3B TEXT {234, 242, 255};
    constexpr cocos2d::ccColor3B MUTED {138, 148, 184};
    inline cocos2d::ccColor4B GRID {34, 231, 245, 64};

    inline cocos2d::ccColor4B withAlpha(cocos2d::ccColor4B c, GLubyte a) { c.a = a; return c; }

    inline cocos2d::ccColor3B rgb(cocos2d::ccColor4B c) { return {c.r, c.g, c.b}; }

    // HSL -> RGB, like osu-framework's Colour4.FromHSL.
    inline cocos2d::ccColor4B fromHSL(float h, float s, float l) {
        auto hue2rgb = [](float p, float q, float t) {
            if (t < 0) t += 1;
            if (t > 1) t -= 1;
            if (t < 1.f / 6) return p + (q - p) * 6 * t;
            if (t < 1.f / 2) return q;
            if (t < 2.f / 3) return p + (q - p) * (2.f / 3 - t) * 6;
            return p;
        };
        float q = l < 0.5f ? l * (1 + s) : l + s - l * s;
        float p = 2 * l - q;
        auto byte = [](float v) { return static_cast<GLubyte>(std::clamp(v, 0.f, 1.f) * 255.f + 0.5f); };
        return {byte(hue2rgb(p, q, h + 1.f / 3)), byte(hue2rgb(p, q, h)), byte(hue2rgb(p, q, h - 1.f / 3)), 255};
    }

    // OverlayColourProvider for an arbitrary scheme hue (osu!: Purple 255, Orange 45, Blue 200, ...).
    struct Scheme {
        float hue;
        cocos2d::ccColor4B get(float s, float l) const { return fromHSL(hue / 360.f, s, l); }
        cocos2d::ccColor4B highlight1() const { return get(1, 0.7f); }
        cocos2d::ccColor4B colour3() const { return get(0.6f, 0.5f); }
        cocos2d::ccColor4B light3() const { return get(0.4f, 0.7f); }
        cocos2d::ccColor4B light4() const { return get(0.4f, 0.5f); }
        cocos2d::ccColor4B light1() const { return get(0.4f, 0.8f); }
        cocos2d::ccColor4B light2() const { return get(0.4f, 0.75f); }
        cocos2d::ccColor4B dark3() const { return get(0.2f, 0.25f); }
        cocos2d::ccColor4B dark4() const { return get(0.2f, 0.2f); }
        cocos2d::ccColor4B dark6() const { return get(0.2f, 0.1f); }
        cocos2d::ccColor4B foreground1() const { return get(0.1f, 0.6f); }
        cocos2d::ccColor4B background1() const { return get(0.1f, 0.4f); }
        cocos2d::ccColor4B background2() const { return get(0.1f, 0.3f); }
        cocos2d::ccColor4B background3() const { return get(0.1f, 0.25f); }
        cocos2d::ccColor4B background4() const { return get(0.1f, 0.2f); }
        cocos2d::ccColor4B background5() const { return get(0.1f, 0.15f); }
        cocos2d::ccColor4B background6() const { return get(0.1f, 0.1f); }
        cocos2d::ccColor4B content1() const { return get(0.4f, 1.f); }
        cocos2d::ccColor4B content2() const { return get(0.4f, 0.9f); }
    };
    inline cocos2d::ccColor4B lerp(cocos2d::ccColor4B a, cocos2d::ccColor4B b, float t) {
        auto mix = [t](GLubyte x, GLubyte y) { return static_cast<GLubyte>(x + (y - x) * t); };
        return {mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b), mix(a.a, b.a)};
    }

    enum class Accent { Cyan, Magenta, Violet, GD };
    inline Accent g_accent = Accent::Cyan;

    // The "accent" setting recolours the primary/secondary neon roles. Called
    // on mod load and again whenever a menu or level select is built, so a
    // changed setting applies the next time one of those screens opens.
    inline void applyAccent() {
        std::string choice = "cyan";
        if (auto mod = geode::Mod::get(); mod && mod->hasSetting("accent")) {
            choice = mod->getSettingValue<std::string>("accent");
        }
        for (auto& c : choice) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

        // Synthwave defaults, restored first so switching away from GD works.
        BACKGROUND1 = {70, 80, 115, 255};
        BACKGROUND2 = {52, 60, 90, 255};
        BACKGROUND3 = {40, 47, 74, 255};
        BACKGROUND4 = {15, 18, 32, 255};
        BACKGROUND4_DARK = {12, 15, 27, 255};
        BACKGROUND5 = {10, 11, 22, 255};
        BACKGROUND6 = {6, 7, 14, 255};
        DARK3 = {30, 36, 64, 255};
        COLOUR3 = {124, 58, 237, 255};
        PINK3 = {255, 63, 164, 255};
        GLASS = {15, 18, 32, 217};
        GLASS_ELEVATED = {22, 27, 46, 232};
        GLASS_DEEP = {9, 11, 22, 240};
        NEON_VIOLET = {124, 58, 237, 255};
        NEON_GREEN = {57, 255, 154, 255};
        PLATE_TOP = {19, 37, 59, 240};
        PLATE_BOTTOM = {8, 16, 30, 246};

        cocos2d::ccColor4B primary;
        cocos2d::ccColor4B secondary;
        if (choice == "magenta") {
            g_accent = Accent::Magenta;
            primary = {255, 63, 164, 255};
            secondary = {34, 231, 245, 255};
        } else if (choice == "violet") {
            g_accent = Accent::Violet;
            primary = {167, 139, 250, 255};
            secondary = {255, 63, 164, 255};
        } else if (choice == "gd") {
            // Classic Geometry Dash: blue glass, blue neon, pink accents and
            // the green of its buttons.
            g_accent = Accent::GD;
            primary = {0, 170, 255, 255};
            secondary = {255, 51, 204, 255};
            BACKGROUND1 = {78, 124, 180, 255};
            BACKGROUND2 = {56, 96, 150, 255};
            BACKGROUND3 = {42, 76, 124, 255};
            BACKGROUND4 = {18, 42, 84, 255};
            BACKGROUND4_DARK = {10, 26, 52, 255};
            BACKGROUND5 = {9, 24, 52, 255};
            BACKGROUND6 = {5, 13, 30, 255};
            DARK3 = {28, 64, 118, 255};
            COLOUR3 = {0, 120, 230, 255};
            PINK3 = {255, 51, 204, 255};
            GLASS = {18, 42, 84, 220};
            GLASS_ELEVATED = {26, 58, 112, 235};
            GLASS_DEEP = {8, 20, 44, 242};
            NEON_VIOLET = {153, 51, 255, 255};
            NEON_GREEN = {0, 255, 102, 255};
            PLATE_TOP = {22, 48, 86, 240};
            PLATE_BOTTOM = {9, 22, 44, 246};
        } else {
            g_accent = Accent::Cyan;
            primary = {34, 231, 245, 255};
            secondary = {255, 63, 164, 255};
        }

        NEON_CYAN = primary;
        HIGHLIGHT1 = primary;
        HIGHLIGHT1_DARK = lerp(primary, {10, 30, 50, 255}, 0.22f);
        NEON_MAGENTA = secondary;
        GLASS_BORDER = lerp(primary, {255, 255, 255, 255}, 0.45f);
        GLASS_BORDER.a = 64;
        PLATE_EDGE = lerp(primary, {255, 255, 255, 255}, 0.42f);
        PLATE_EDGE.a = 210;
        GRID = withAlpha(primary, 64);
    }
}

// GD units per osu! pixel. osu! lays its UI out for a 768px-tall screen; the
// "ui-scale" setting enlarges that (phones are physically small), capped so the
// layout never gets narrower than osu!'s 4:3 minimum of 1024 pixels.
inline float unitScale() {
    auto win = cocos2d::CCDirector::sharedDirector()->getWinSize();
    float user = geode::Mod::get()->getSettingValue<int64_t>("ui-scale") / 100.f;
    float widest = win.width / win.height * 768.f / 1024.f;
    return win.height / 768.f * std::clamp(user, 0.5f, std::max(1.f, widest));
}

// Set while a full overlay (settings, etc.) is open, so the menu underneath
// stops reacting to hover. Touches are already swallowed by the overlay.
inline bool g_overlayOpen = false;

// A screen outside the menu asks the next menu to open the icon kit once it
// is built (the level select's palette does this).
inline bool g_pendingGarage = false;

// A GD popup (or another mod's) is open over the current scene: the daily page,
// gauntlets, alerts. Their touch priority doesn't cover our menu's own
// delegates, so the menu checks this itself. Pages we run hidden don't count.
bool popupOnTop();

// The main menu's logo and buttons ignore hover and clicks.
inline bool menuBlocked() { return g_overlayOpen || popupOnTop(); }

// Open floating cards (account, now playing). They're drawn over the full
// overlays, but an overlay built while a GD popup exists (the hidden rewards /
// quests pages) gets GD's forced touch priority and would take their touches
// first: overlays let touches on these cards through.
inline std::vector<cocos2d::CCNode*> g_openCards;

inline bool touchOnOpenCard(cocos2d::CCPoint world) {
    for (auto card : g_openCards) {
        auto local = card->convertToNodeSpace(world);
        auto size = card->getContentSize();
        if (local.x >= 0 && local.y >= 0 && local.x <= size.width && local.y <= size.height) return true;
    }
    return false;
}

inline void setCardOpen(cocos2d::CCNode* card, bool open) {
    std::erase(g_openCards, card);
    if (open) g_openCards.push_back(card);
}

} // namespace lazer
