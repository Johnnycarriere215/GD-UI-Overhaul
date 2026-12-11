#pragma once

#include <Geode/cocos/include/cocos2d.h>
#include <vector>

namespace lazer {

// The backdrop behind the menus: a calm charcoal wash, a little darker at the
// bottom, with a wide soft light from above and a few faint points. Purely
// procedural, so it needs no bundled textures and vanishes with the mod.
// (The class keeps its old name; the neon sky is gone.)
class SynthwaveBackdrop : public cocos2d::CCNode {
public:
    static SynthwaveBackdrop* create();

    void update(float dt) override;

protected:
    bool init() override;

    void drawStatic();
    void drawGrid();

    cocos2d::CCDrawNode* m_static = nullptr;
    cocos2d::CCDrawNode* m_grid = nullptr;
    cocos2d::CCSize m_win;
    float m_horizon = 0;
    float m_time = 0;
    struct Star {
        cocos2d::CCPoint pos;
        float radius;
        GLubyte alpha;
        float phase;
    };
    std::vector<Star> m_stars;
};

} // namespace lazer
