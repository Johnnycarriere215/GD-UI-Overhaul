#include "SynthwaveBackdrop.hpp"

#include "Theme.hpp"

#include <cmath>
#include <random>

using namespace cocos2d;

namespace lazer {

namespace {
    ccColor4F f(ccColor4B c) {
        return {c.r / 255.f, c.g / 255.f, c.b / 255.f, c.a / 255.f};
    }

    // Sky at the horizon, fading to space at the top. Deep teal-navy, like the
    // reference HUD's glowing room rather than a sunset.
    constexpr ccColor4B HORIZON_SKY {13, 46, 64, 255};
    constexpr ccColor4B TOP_SKY {3, 6, 13, 255};
    constexpr ccColor4B GROUND_LOW {3, 8, 15, 255};
    constexpr ccColor4B GROUND_HIGH {9, 27, 39, 255};

    void quad(CCDrawNode* draw, CCPoint a, CCPoint b, CCPoint c, CCPoint d, ccColor4B color) {
        CCPoint points[4] {a, b, c, d};
        draw->drawPolygon(points, 4, f(color), 0, f(color));
    }

    void pyramid(CCDrawNode* draw, float cx, float baseY, float halfWidth, float height, ccColor4B edge) {
        CCPoint points[3] {
            {cx - halfWidth, baseY},
            {cx + halfWidth, baseY},
            {cx, baseY + height},
        };
        draw->drawPolygon(points, 3, f({6, 7, 16, 255}), 1.4f, f(edge));
        // A lit face, so the silhouette reads as a low-poly solid.
        CCPoint lit[3] {
            {cx, baseY + height},
            {cx + halfWidth, baseY},
            {cx, baseY},
        };
        draw->drawPolygon(lit, 3, f({13, 10, 30, 255}), 0, f(edge));
    }
}

SynthwaveBackdrop* SynthwaveBackdrop::create() {
    auto ret = new SynthwaveBackdrop();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool SynthwaveBackdrop::init() {
    if (!CCNode::init()) return false;
    m_win = CCDirector::sharedDirector()->getWinSize();
    this->setContentSize(m_win);
    this->setAnchorPoint({0, 0});
    this->setPosition({0, 0});
    m_horizon = m_win.height * 0.42f;

    m_static = CCDrawNode::create();
    this->addChild(m_static, 0);
    m_grid = CCDrawNode::create();
    this->addChild(m_grid, 1);

    std::mt19937 rng(0x5EED);
    std::uniform_real_distribution<float> xd(0.f, m_win.width);
    std::uniform_real_distribution<float> yd(m_horizon + m_win.height * 0.02f, m_win.height * 0.98f);
    std::uniform_real_distribution<float> rd(0.5f, 1.6f);
    std::uniform_real_distribution<float> pd(0.f, 6.28f);
    for (int i = 0; i < 64; i++) {
        m_stars.push_back({{xd(rng), yd(rng)}, rd(rng), static_cast<GLubyte>(110 + rng() % 120), pd(rng)});
    }

    drawStatic();
    this->scheduleUpdate();
    return true;
}

void SynthwaveBackdrop::drawStatic() {
    auto win = m_win;
    float horizon = m_horizon;

    // Sky: horizontal bands from the horizon up to space.
    constexpr int SKY_BANDS = 36;
    for (int i = 0; i < SKY_BANDS; i++) {
        float t0 = static_cast<float>(i) / SKY_BANDS;
        float t1 = static_cast<float>(i + 1) / SKY_BANDS;
        float y0 = horizon + (win.height - horizon) * t0;
        float y1 = horizon + (win.height - horizon) * t1;
        quad(m_static, {0, y0}, {win.width, y0}, {win.width, y1}, {0, y1},
             theme::lerp(HORIZON_SKY, TOP_SKY, t0));
    }
    // Ground: nearly black, warming towards the horizon line.
    constexpr int GROUND_BANDS = 14;
    for (int i = 0; i < GROUND_BANDS; i++) {
        float t0 = static_cast<float>(i) / GROUND_BANDS;
        float t1 = static_cast<float>(i + 1) / GROUND_BANDS;
        float y0 = horizon * t0;
        float y1 = horizon * t1;
        quad(m_static, {0, y0}, {win.width, y0}, {win.width, y1}, {0, y1},
             theme::lerp(GROUND_LOW, GROUND_HIGH, t0));
    }

    // Stars above the horizon.
    for (auto const& star : m_stars) {
        m_static->drawDot(star.pos, star.radius, f({210, 225, 255, star.alpha}));
    }

    // The horizon bloom: a wide, soft cyan glow instead of the retro sun, so
    // the HUD reads like the reference's lit floor.
    float cx = win.width * 0.5f;
    float cy = horizon;
    float r = win.height * 0.30f;
    for (int ring = 6; ring >= 1; ring--) {
        float rr = r * (0.35f + ring * 0.12f);
        m_static->drawDot({cx, cy}, rr,
                          f(theme::withAlpha(theme::NEON_CYAN, static_cast<GLubyte>(7 + (6 - ring) * 3))));
    }

    // Horizon glow: a bright cyan line with a magenta undertone above it.
    for (int i = 0; i < 5; i++) {
        float y = horizon + i * 1.8f;
        m_static->drawSegment({0, y}, {win.width, y}, 1.6f,
                              f(theme::withAlpha(theme::NEON_CYAN, static_cast<GLubyte>(80 - i * 13))));
    }
    m_static->drawSegment({0, horizon - 1.f}, {win.width, horizon - 1.f}, 1.f,
                          f(theme::withAlpha(theme::NEON_MAGENTA, 55)));

    // Low-poly pyramids standing on the horizon on the right.
    pyramid(m_static, win.width * 0.80f, horizon, win.width * 0.085f, win.height * 0.19f,
            theme::withAlpha(theme::NEON_CYAN, 140));
    pyramid(m_static, win.width * 0.91f, horizon, win.width * 0.11f, win.height * 0.27f,
            theme::withAlpha(theme::NEON_VIOLET, 110));
    pyramid(m_static, win.width * 0.68f, horizon, win.width * 0.055f, win.height * 0.10f,
            theme::withAlpha(theme::NEON_CYAN, 100));
}

void SynthwaveBackdrop::drawGrid() {
    m_grid->clear();
    auto win = m_win;
    float horizon = m_horizon;
    float cx = win.width * 0.5f;

    // Converging vertical lines.
    for (int i = -14; i <= 14; i++) {
        float bottomX = cx + i * (win.width * 0.105f);
        float topX = cx + i * (win.width * 0.006f);
        m_grid->drawSegment({topX, horizon}, {bottomX, 0}, 0.8f, f(theme::withAlpha(theme::NEON_CYAN, 64)));
    }

    // Horizontal lines travelling towards the viewer.
    constexpr int LINES = 15;
    float phase = std::fmod(m_time * 0.20f, 1.f);
    for (int i = 0; i < LINES; i++) {
        float t = (i + phase) / LINES;
        if (t <= 0.f) continue;
        float y = horizon - horizon * std::pow(t, 2.1f);
        GLubyte alpha = static_cast<GLubyte>(std::clamp(30.f + t * 95.f, 0.f, 255.f));
        m_grid->drawSegment({0, y}, {win.width, y}, 0.9f + t * 0.8f, f(theme::withAlpha(theme::NEON_CYAN, alpha)));
    }
}

void SynthwaveBackdrop::update(float dt) {
    m_time += dt;
    drawGrid();
}

} // namespace lazer
