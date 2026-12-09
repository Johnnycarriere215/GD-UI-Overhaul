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

    // Sky at the horizon, fading to space at the top.
    constexpr ccColor4B HORIZON_SKY {38, 12, 62, 255};
    constexpr ccColor4B TOP_SKY {4, 5, 14, 255};
    constexpr ccColor4B GROUND_LOW {4, 3, 10, 255};
    constexpr ccColor4B GROUND_HIGH {18, 8, 32, 255};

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

    // The sun: a magenta disc with retro slits, sitting on the horizon.
    float cx = win.width * 0.72f;
    float cy = horizon + win.height * 0.015f;
    float r = win.height * 0.155f;
    for (int ring = 3; ring >= 1; ring--) {
        float rr = r * (1.f + ring * 0.18f);
        m_static->drawDot({cx, cy}, rr, f({255, 63, 164, static_cast<GLubyte>(10 + (3 - ring) * 6)}));
    }
    constexpr int SEGMENTS = 64;
    CCPoint circle[SEGMENTS];
    for (int i = 0; i < SEGMENTS; i++) {
        float a = 2.f * 3.14159265f * i / SEGMENTS;
        circle[i] = CCPoint(cx + std::cos(a) * r, cy + std::sin(a) * r);
    }
    m_static->drawPolygon(circle, SEGMENTS, f({255, 63, 164, 235}), 0, f({255, 63, 164, 235}));
    // Slits widen towards the bottom of the disc (the classic retro sun).
    for (int i = 0; i < 6; i++) {
        float y = cy - r * 0.62f + i * r * 0.22f;
        float h = r * (0.025f + i * 0.012f);
        float half = r * std::sqrt(std::max(0.f, 1.f - std::pow((cy - y) / r, 2.f)));
        ccColor4B sky = theme::lerp(GROUND_HIGH, GROUND_LOW, (y / std::max(1.f, horizon)));
        quad(m_static, {cx - half, y}, {cx + half, y}, {cx + half, y + h}, {cx - half, y + h}, sky);
    }

    // Horizon glow.
    for (int i = 0; i < 5; i++) {
        float y = horizon + i * 1.8f;
        m_static->drawSegment({0, y}, {win.width, y}, 1.6f,
                              f({255, 63, 164, static_cast<GLubyte>(70 - i * 12)}));
    }

    // Low-poly pyramids standing on the horizon on the right.
    pyramid(m_static, win.width * 0.80f, horizon, win.width * 0.085f, win.height * 0.19f,
            theme::withAlpha(theme::NEON_CYAN, 120));
    pyramid(m_static, win.width * 0.91f, horizon, win.width * 0.11f, win.height * 0.27f,
            theme::withAlpha(theme::NEON_MAGENTA, 110));
    pyramid(m_static, win.width * 0.68f, horizon, win.width * 0.055f, win.height * 0.10f,
            theme::withAlpha(theme::NEON_VIOLET, 120));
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
        m_grid->drawSegment({topX, horizon}, {bottomX, 0}, 0.7f, f(theme::withAlpha(theme::NEON_CYAN, 46)));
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
