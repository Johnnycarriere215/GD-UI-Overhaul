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
    // Neutral system greys and one blue accent, the way a system app is built:
    // greys for structure, colour only for state. Kept under the old names so
    // every screen picks the new scheme up at once.
    inline cocos2d::ccColor4B BACKGROUND4 {28, 28, 30, 255};      // raised surface (#1C1C1E)
    inline cocos2d::ccColor4B BACKGROUND5 {10, 10, 11, 255};      // page background
    inline cocos2d::ccColor4B BACKGROUND6 {0, 0, 0, 255};         // deepest background
    inline cocos2d::ccColor4B DARK3 {44, 44, 46, 255};            // raised control (#2C2C2E)
    inline cocos2d::ccColor4B COLOUR3 {10, 132, 255, 255};        // accent fill
    inline cocos2d::ccColor4B HIGHLIGHT1 {10, 132, 255, 255};     // accent highlight (recoloured by "accent")
    constexpr cocos2d::ccColor3B CONTENT1 {245, 245, 247};
    constexpr cocos2d::ccColor3B CONTENT2 {199, 199, 204};
    constexpr cocos2d::ccColor3B LIGHT1 {152, 152, 157};          // secondary label
    constexpr cocos2d::ccColor3B FOREGROUND1 {120, 120, 125};
    inline cocos2d::ccColor4B BACKGROUND1 {84, 84, 88, 255};
    inline cocos2d::ccColor4B BACKGROUND2 {58, 58, 60, 255};
    inline cocos2d::ccColor4B BACKGROUND3 {44, 44, 46, 255};
    constexpr cocos2d::ccColor4B DARK2 {36, 36, 38, 255};
    constexpr cocos2d::ccColor4B DARK4 {24, 24, 26, 255};
    constexpr cocos2d::ccColor4B LIGHT3 {58, 58, 60, 255};
    constexpr cocos2d::ccColor4B LIGHT4 {44, 44, 46, 255};
    // Colour4.Darken(x) divides by 1 + x.
    inline cocos2d::ccColor4B BACKGROUND4_DARK {22, 22, 24, 255};  // form controls
    inline cocos2d::ccColor4B HIGHLIGHT1_DARK {10, 110, 215, 255};
    constexpr cocos2d::ccColor4B ORANGE1 {255, 159, 10, 255};
    constexpr cocos2d::ccColor4B RED1 {255, 69, 58, 255};
    inline cocos2d::ccColor4B PINK3 {255, 45, 85, 255};

    // Surfaces. The whole set is reset by applyAccent(), so switching the
    // accent never leaves a stale surface behind.
    inline cocos2d::ccColor4B GLASS {28, 28, 30, 235};
    inline cocos2d::ccColor4B GLASS_ELEVATED {44, 44, 46, 240};
    inline cocos2d::ccColor4B GLASS_DEEP {18, 18, 20, 245};
    inline cocos2d::ccColor4B GLASS_BORDER {255, 255, 255, 26};
    inline cocos2d::ccColor4B NEON_CYAN {10, 132, 255, 255};      // the accent
    inline cocos2d::ccColor4B NEON_MAGENTA {255, 45, 85, 255};
    inline cocos2d::ccColor4B NEON_VIOLET {94, 92, 230, 255};
    inline cocos2d::ccColor4B NEON_GREEN {52, 199, 89, 255};

    // The HUD's plates (RoundedBox::plate): soft grey surfaces with a hairline
    // edge, a gentle top-down gradient and a wide soft shadow. Headings are
    // white, as on a system sheet; the accent marks state.
    inline cocos2d::ccColor4B PLATE_TOP {30, 30, 32, 242};
    inline cocos2d::ccColor4B PLATE_BOTTOM {20, 20, 22, 248};
    inline cocos2d::ccColor4B PLATE_EDGE {255, 255, 255, 40};
    inline cocos2d::ccColor4B GOLD {255, 255, 255, 255};          // headings: white
    inline cocos2d::ccColor4B GOLD_DEEP {152, 152, 157, 255};
    // The big action buttons: resume green, restart orange, practice blue, quit red.
    inline cocos2d::ccColor4B ACTION_GREEN {52, 199, 89, 255};
    inline cocos2d::ccColor4B ACTION_GOLD {255, 159, 10, 255};
    inline cocos2d::ccColor4B ACTION_BLUE {10, 132, 255, 255};
    inline cocos2d::ccColor4B ACTION_RED {255, 59, 48, 255};
    inline cocos2d::ccColor4B ACTION_VIOLET {94, 92, 230, 255};
    constexpr cocos2d::ccColor3B TEXT {245, 245, 247};
    constexpr cocos2d::ccColor3B MUTED {152, 152, 157};
    inline cocos2d::ccColor4B GRID {255, 255, 255, 22};

    inline cocos2d::ccColor4B withAlpha(cocos2d::ccColor4B c, GLubyte a) { c.a = a; return c; }
    inline cocos2d::ccColor4B withAlpha(cocos2d::ccColor3B c, GLubyte a) { return {c.r, c.g, c.b, a}; }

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

    inline cocos2d::ccColor4B lerp(cocos2d::ccColor4B a, cocos2d::ccColor4B b, float t) {
        auto mix = [t](GLubyte x, GLubyte y) { return static_cast<GLubyte>(x + (y - x) * t); };
        return {mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b), mix(a.a, b.a)};
    }

    // A screen's colour roles. The HUD's own palette replaced osu!'s per-page
    // HSL schemes: every page is the same neutral charcoal, and `hue` only
    // tints the waves that sweep in when a page opens, so the pages still feel
    // different from each other.
    struct Scheme {
        float hue;
        cocos2d::ccColor4B get(float s, float l) const { return fromHSL(hue / 360.f, s, l); }
        // Page identity: the swept-in waves and the icon beside a page's title.
        cocos2d::ccColor4B highlight1() const { return NEON_CYAN; }
        cocos2d::ccColor4B colour3() const { return NEON_VIOLET; }
        cocos2d::ccColor4B light3() const { return {44, 44, 46, 255}; }
        cocos2d::ccColor4B light4() const { return {28, 28, 30, 255}; }
        cocos2d::ccColor4B light1() const { return NEON_CYAN; }
        cocos2d::ccColor4B light2() const { return lerp(NEON_CYAN, {255, 255, 255, 255}, 0.45f); }
        cocos2d::ccColor4B dark3() const { return PLATE_TOP; }
        cocos2d::ccColor4B dark4() const { return PLATE_BOTTOM; }
        cocos2d::ccColor4B dark6() const { return GLASS_DEEP; }
        cocos2d::ccColor4B foreground1() const { return {MUTED.r, MUTED.g, MUTED.b, 255}; }
        cocos2d::ccColor4B background1() const { return {82, 82, 86, 255}; }
        cocos2d::ccColor4B background2() const { return {58, 58, 60, 255}; }
        cocos2d::ccColor4B background3() const { return {44, 44, 46, 255}; }
        // Cards sit a step brighter than the page they lie on.
        cocos2d::ccColor4B background4() const { return PLATE_TOP; }
        cocos2d::ccColor4B background5() const { return {12, 12, 13, 255}; }
        cocos2d::ccColor4B background6() const { return {5, 5, 6, 255}; }
        cocos2d::ccColor4B content1() const { return {TEXT.r, TEXT.g, TEXT.b, 255}; }
        cocos2d::ccColor4B content2() const { return {MUTED.r, MUTED.g, MUTED.b, 255}; }
    };
    enum class Accent { Blue, Graphite, Violet, GD, Cyan, Magenta };
    inline Accent g_accent = Accent::Blue;

    // The "accent" setting recolours the primary/secondary neon roles. Called
    // on mod load and again whenever a menu or level select is built, so a
    // changed setting applies the next time one of those screens opens.
    inline void applyAccent() {
        std::string choice = "blue";
        if (auto mod = geode::Mod::get(); mod && mod->hasSetting("accent")) {
            choice = mod->getSettingValue<std::string>("accent");
        }
        for (auto& c : choice) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

        // Neutral surfaces, restored first so switching the accent never
        // leaves a stale colour behind.
        BACKGROUND1 = {84, 84, 88, 255};
        BACKGROUND2 = {58, 58, 60, 255};
        BACKGROUND3 = {44, 44, 46, 255};
        BACKGROUND4 = {28, 28, 30, 255};
        BACKGROUND4_DARK = {22, 22, 24, 255};
        BACKGROUND5 = {10, 10, 11, 255};
        BACKGROUND6 = {0, 0, 0, 255};
        DARK3 = {44, 44, 46, 255};
        COLOUR3 = {10, 132, 255, 255};
        PINK3 = {255, 45, 85, 255};
        GLASS = {28, 28, 30, 235};
        GLASS_ELEVATED = {44, 44, 46, 240};
        GLASS_DEEP = {18, 18, 20, 245};
        GLASS_BORDER = {255, 255, 255, 26};
        NEON_VIOLET = {94, 92, 230, 255};
        NEON_GREEN = {52, 199, 89, 255};
        PLATE_TOP = {30, 30, 32, 242};
        PLATE_BOTTOM = {20, 20, 22, 248};
        PLATE_EDGE = {255, 255, 255, 40};
        GRID = {255, 255, 255, 22};

        cocos2d::ccColor4B primary;
        cocos2d::ccColor4B secondary;
        if (choice == "graphite" || choice == "grey" || choice == "gray") {
            g_accent = Accent::Graphite;
            primary = {199, 199, 204, 255};
            secondary = {142, 142, 147, 255};
        } else if (choice == "violet" || choice == "magenta") {
            g_accent = Accent::Violet;
            primary = {94, 92, 230, 255};
            secondary = {255, 45, 85, 255};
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
            g_accent = Accent::Blue;
            primary = {10, 132, 255, 255};
            secondary = {255, 45, 85, 255};
        }

        NEON_CYAN = primary;
        HIGHLIGHT1 = primary;
        HIGHLIGHT1_DARK = lerp(primary, {10, 20, 40, 255}, 0.22f);
        NEON_MAGENTA = secondary;
        COLOUR3 = primary;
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

    // Section headers read as sentences, as in a system app: only the first
    // letter is raised (the labels are authored in lower case).
    inline std::string capitalized(std::string text) {
        if (!text.empty()) text[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(text[0])));
        return text;
    }

} // namespace lazer
