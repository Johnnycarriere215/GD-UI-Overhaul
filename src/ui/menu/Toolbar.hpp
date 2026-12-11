#pragma once

#include "../core/Easing.hpp"
#include "../core/RoundedBox.hpp"

#include <Geode/cocos/include/cocos2d.h>
#include <array>
#include <functional>
#include <string>
#include <vector>

namespace lazer {

// A square toolbar button with hover highlight and a tooltip that drops
// below the bar (osu.Game/Overlays/Toolbar/ToolbarButton.cs).
class ToolbarButton : public cocos2d::CCNode, public cocos2d::CCTouchDelegate {
public:
    // `icon` is either an icon-font glyph node or any sprite; it gets scaled to fit.
    static ToolbarButton* create(cocos2d::CCNode* icon, std::string const& tooltip, float height,
                                 std::function<void()> action);

    void update(float dt) override;
    void onEnter() override;
    void onExit() override;
    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent*) override;
    void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent*) override;

    void setEnabled(bool e) { m_enabled = e; }

protected:
    bool init(cocos2d::CCNode* icon, std::string const& tooltip, float height, std::function<void()> action);
    bool containsWorldPoint(cocos2d::CCPoint p);
    bool interactive();
    void clampTooltip();

    std::function<void()> m_action;
    RoundedBox* m_hoverBg = nullptr;
    cocos2d::CCNode* m_icon = nullptr;
    float m_iconBaseScale = 1.f;
    cocos2d::CCNode* m_tooltip = nullptr;
    Tweened<float> m_hoverAlpha {0.f};
    Tweened<float> m_flash {0.f};
    Tweened<float> m_iconScale {1.f};
    bool m_hovered = false;
    bool m_pressed = false;
    bool m_enabled = true;
};

class ToolbarTab;

// osu!'s top toolbar (osu.Game/Overlays/Toolbar/Toolbar.cs) in the reference's
// HUD dress, shown while the button system is open: the player badge, a strip
// of upper-case navigation tabs (the open page's tab lit gold), the currency
// chips and the right-hand metrics. Gathers GD's side/bottom menu buttons,
// including buttons other mods added there, so nothing is lost when hidden.
class Toolbar : public cocos2d::CCNode {
public:
    struct Item {
        cocos2d::CCNode* icon;
        std::string tooltip;
        std::function<void()> action;
    };

    static Toolbar* create();

    void addLeft(Item item);
    void addRight(Item item);

    // A navigation tab: upper-case label in a bevelled chip, lit gold while its
    // page is open. Returns the tab's index, for setActiveTab().
    int addTab(std::string const& label, std::string const& tooltip, std::function<void()> action);
    void setActiveTab(int index) { m_activeTab = index; }
    // Asked every frame: which tab is open right now (-1 for none).
    void setActiveTabProvider(std::function<int()> provider) { m_activeTabProvider = std::move(provider); }
    // User section at the far right: name + avatar circle (`avatar` is drawn
    // inside it, e.g. the player's icon; nullptr shows a generic user glyph).
    void setUser(std::string const& name, cocos2d::CCNode* avatar, std::function<void()> action);

    void show();
    void hide();
    float height() const { return m_height; }
    // What the search pill in the status bar does (the level search).
    void setActiveTabFromPage() { if (m_activeTabProvider) m_activeTab = m_activeTabProvider(); }
    void setSearch(std::function<void()> action);
    // Whether a panel or overlay sits under the bar right now: the shadow under
    // the bar then hides, so it doesn't darken the top of that panel.
    void setCoveredCheck(std::function<bool()> covered) { m_covered = std::move(covered); }

    void update(float dt) override;

protected:
    bool init() override;
    void layout();
    void updateStatus();

    float m_height = 0;
    cocos2d::CCNode* m_content = nullptr;
    std::vector<ToolbarButton*> m_left;
    std::vector<ToolbarButton*> m_right;
    std::vector<ToolbarTab*> m_tabs;
    int m_activeTab = -1;
    std::function<int()> m_activeTabProvider;
    cocos2d::CCNode* m_user = nullptr;
    cocos2d::CCLabelBMFont* m_clock = nullptr;
    cocos2d::CCLabelBMFont* m_running = nullptr;
    cocos2d::CCLabelBMFont* m_fps = nullptr;
    cocos2d::CCLabelBMFont* m_volume = nullptr;
    cocos2d::CCNode* m_search = nullptr;
    std::function<void()> m_searchAction;
    struct StatPill {
        cocos2d::CCNode* node = nullptr;
        cocos2d::CCLabelBMFont* label = nullptr;
        char const* key = "0";
    };
    std::array<StatPill, 5> m_pills {};
    cocos2d::CCNode* m_stats = nullptr;
    float m_runningSeconds = 0;
    float m_fpsAverage = 60.f;
    float m_statusAge = 0.f;
    float m_rightEdge = 0;

    Tweened<float> m_offset {1.f}; // 0 = shown, 1 = fully above the screen
    Tweened<float> m_alpha {0.f};
    cocos2d::CCLayerGradient* m_shadow = nullptr;
    Tweened<float> m_shadowAlpha {1.f};
    bool m_shadowShown = true;
    std::function<bool()> m_covered;
};

// Snapshot any node (e.g. a mod's menu button sprite) into a plain sprite.
cocos2d::CCSprite* snapshotNode(cocos2d::CCNode* node);

} // namespace lazer
