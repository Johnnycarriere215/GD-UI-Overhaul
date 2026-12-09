#pragma once

#include "../core/Easing.hpp"
#include "../core/RoundedBox.hpp"

#include <Geode/cocos/include/cocos2d.h>
#include <functional>
#include <string>
#include <vector>

namespace lazer {

class DockButton;

// The floating dark-glass navigation dock at the bottom of the menu and level
// select: large icon buttons with hotkey hints, plus a separated tray where
// other mods' buttons sit so nothing overlaps the lazer controls.
class BottomDock : public cocos2d::CCNode {
public:
    struct Item {
        cocos2d::CCNode* icon = nullptr;
        std::string label;
        std::string key;
        std::function<void()> action;
        bool accent = false;
    };

    static BottomDock* create(float k);

    void add(Item item);
    // Another mod's button: keeps its own icon, shown in the separated tray.
    void addExternal(cocos2d::CCNode* icon, std::string const& tooltip, std::function<void()> action);
    bool hasExternals() const { return !m_mods.empty(); }

    float height() const { return m_height; }
    float width() const { return m_width; }

    void show();
    void hide();
    // Press a core slot as if clicked (hotkeys 1-5).
    void press(size_t index);
    void update(float dt) override;

protected:
    bool init(float k);
    void layout();

    float m_k = 1;
    float m_height = 0;
    float m_width = 0;
    cocos2d::CCNode* m_content = nullptr;
    RoundedBox* m_back = nullptr;
    cocos2d::CCNode* m_divider = nullptr;
    std::vector<DockButton*> m_core;
    std::vector<DockButton*> m_mods;
    Tweened<float> m_offset {1.f};
    Tweened<float> m_alpha {0.f};
};

} // namespace lazer
