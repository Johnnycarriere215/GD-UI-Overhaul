#pragma once

#include "../core/Easing.hpp"
#include "../core/RoundedBox.hpp"

#include <Geode/Geode.hpp>
#include <functional>
#include <string>
#include <vector>

namespace lazer {

// Ctrl+K: a searchable list of jumps and actions, drawn as one dark-glass
// card over the current screen. It only calls the owning layer's existing
// handlers, so it adds no new navigation paths.
class CommandPalette : public cocos2d::CCNode, public cocos2d::CCTouchDelegate {
public:
    // Row accent, so navigation, editing and utilities read apart at a glance.
    enum class Tone { Cyan, Magenta, Violet, Green };

    struct Item {
        char const* icon = nullptr;
        std::string label;
        std::string hint;
        std::function<void()> action;
        Tone tone = Tone::Cyan;
    };

    static CommandPalette* create(std::vector<Item> items);

    void open();
    void close();
    bool isOpen() const { return m_open; }
    // Keyboard, forwarded by the owning layer. Returns true when handled.
    bool handleKey(cocos2d::enumKeyCodes key);

    void update(float dt) override;
    void onEnter() override;
    void onExit() override;
    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent*) override;
    void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent*) override;

protected:
    bool init(std::vector<Item> items);
    void rebuild();
    void runSelected();
    void applyFilter();

    std::vector<Item> m_items;
    std::vector<size_t> m_visible;
    std::vector<cocos2d::CCNode*> m_rows;
    std::vector<RoundedBox*> m_rowBgs;
    cocos2d::CCNode* m_panel = nullptr;
    cocos2d::CCNode* m_list = nullptr;
    geode::TextInput* m_input = nullptr;
    cocos2d::CCLayerColor* m_dim = nullptr;
    cocos2d::CCLabelBMFont* m_empty = nullptr;
    cocos2d::CCLabelBMFont* m_count = nullptr;
    cocos2d::CCLabelBMFont* m_footerHint = nullptr;
    RoundedBox* m_footerLine = nullptr;
    std::string m_query;
    size_t m_selected = 0;
    int m_hovered = -1;
    float m_k = 1;
    float m_panelW = 0;
    float m_panelTop = 0;
    bool m_open = false;
    Tweened<float> m_alpha {0.f};
    Tweened<float> m_scale {0.96f};
};

} // namespace lazer
