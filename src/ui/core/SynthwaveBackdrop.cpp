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

    // A calm charcoal wash, darker towards the bottom: the quiet backdrop an
    // app puts behind its content. No horizon, no sun, no silhouettes.
    constexpr ccColor4B TOP_SKY {19, 19, 21, 255};
    constexpr ccColor4B HORIZON_SKY {11, 11, 12, 255};
    constexpr ccColor4B GROUND_LOW {4, 4, 5, 255};
    constexpr ccColor4B GROUND_HIGH {9, 9, 10, 255};

    void quad(CCDrawNode* draw, CCPoint a, CCPoint b, CCPoint c, CCPoint d, ccColor4B color) {
        CCPoint points[4] {a, b, c, d};
        draw->drawPolygon(points, 4, f(color), 0, f(color));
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
    std::uniform_real_distribution<float> yd(m_win.height * 0.45f, m_win.height * 0.97f);
    std::uniform_real_distribution<float> rd(0.4f, 1.2f);
    std::uniform_real_distribution<float> pd(0.f, 6.28f);
    // A scattering of very faint points: texture, not a starry sky.
    for (int i = 0; i < 42; i++) {
        m_stars.push_back({{xd(rng), yd(rng)}, rd(rng), static_cast<GLubyte>(14 + rng() % 16), pd(rng)});
    }

    drawStatic();
    this->scheduleUpdate();
    return true;
}

void SynthwaveBackdrop::drawStatic() {
    auto win = m_win;

    // Sky: charcoal at the top, fading down to near black.
    constexpr int SKY_BANDS = 40;
    for (int i = 0; i < SKY_BANDS; i++) {
        float t0 = static_cast<float>(i) / SKY_BANDS;
        float t1 = static_cast<float>(i + 1) / SKY_BANDS;
        float y0 = win.height * t0;
        float y1 = win.height * t1;
        quad(m_static, {0, y0}, {win.width, y0}, {win.width, y1}, {0, y1},
             theme::lerp(GROUND_LOW, TOP_SKY, t0));
    }
    // Ground: a slightly lifted band at the very bottom, so the dock separates
    // from the page without a line.
    quad(m_static, {0, 0}, {win.width, 0}, {win.width, win.height * 0.18f}, {0, win.height * 0.18f},
         theme::withAlpha(GROUND_HIGH, 200));

    // Faint points.
    for (auto const& star : m_stars) {
        m_static->drawDot(star.pos, star.radius, f({235, 235, 240, star.alpha}));
    }

    // A wide, very soft light from above the middle: depth without a glow.
    float cx = win.width * 0.5f;
    float cy = win.height * 0.92f;
    for (int ring = 6; ring >= 1; ring--) {
        float rr = win.height * (0.12f + ring * 0.13f);
        m_static->drawDot({cx, cy}, rr, f({255, 255, 255, static_cast<GLubyte>(2 + (6 - ring))}));
    }
}

void SynthwaveBackdrop::drawGrid() {
    // Nothing moves behind the content any more. The method stays so the
    // update loop keeps its shape.
    m_grid->clear();
}

void SynthwaveBackdrop::update(float dt) {
    m_time += dt;
}

} // namespace lazer
