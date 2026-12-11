#include "BottomDock.hpp"

#include "../../audio/Sfx.hpp"
#include "Text.hpp"
#include "Theme.hpp"

#include <Geode/Geode.hpp>
#include <algorithm>

using namespace geode::prelude;

namespace lazer {

namespace {
    constexpr float DOCK_HEIGHT = 66.f;
    constexpr float DOCK_MARGIN = 12.f;
    constexpr float CORNER = 18.f;

    void fitInto(CCNode* node, float box) {
        auto size = node->getContentSize();
        float largest = std::max(size.width, size.height);
        if (largest > 0) node->setScale(box / largest);
    }

    bool contains(CCNode* node, CCPoint world) {
        auto local = node->convertToNodeSpace(world);
        auto size = node->getContentSize();
        return local.x >= 0 && local.y >= 0 && local.x <= size.width && local.y <= size.height;
    }

    void setOpacityDeep(CCNode* node, GLubyte o) {
        if (auto rgba = typeinfo_cast<CCRGBAProtocol*>(node)) rgba->setOpacity(o);
        for (auto child : CCArrayExt<CCNode*>(node->getChildren())) setOpacityDeep(child, o);
    }
}

// One dock slot: icon above a label, with its hotkey in the corner.
class DockButton : public CCNode, public CCTouchDelegate {
public:
    static DockButton* create(CCNode* icon, std::string const& label, std::string const& key,
                              float k, bool accent, std::function<void()> action) {
        auto ret = new DockButton();
        if (ret->init(icon, label, key, k, accent, std::move(action))) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    float desiredWidth() const { return m_width; }
    void trigger() { if (m_action) m_action(); }

    void onEnter() override {
        CCNode::onEnter();
        CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -131, true);
        this->scheduleUpdate();
    }

    void onExit() override {
        CCDirector::sharedDirector()->getTouchDispatcher()->removeDelegate(this);
        CCNode::onExit();
    }

    void update(float dt) override {
        bool on = this->isVisible() && !popupOnTop() && contains(this, geode::cocos::getMousePos());
        if (on != m_hovered) {
            m_hovered = on;
            if (on) sfx::hover(sfx::sound::DEFAULT_HOVER);
            m_hoverAlpha.to(on ? 1.f : 0.f, 160, on ? Easing::OutQuint : Easing::None);
            m_iconScale.to(on ? 1.14f : 1.f, 260, on ? Easing::OutQuint : Easing::Out);
        }
        m_hoverAlpha.update(dt);
        m_flash.update(dt);
        m_iconScale.update(dt);
        m_press.update(dt);

        float glow = std::clamp(std::max(m_hoverAlpha.get(), m_flash.get()), 0.f, 1.f);
        m_hover->setOpacity(static_cast<GLubyte>(glow * 255));
        // A neon rule lights up under the slot the pointer is on. It's drawn in
        // the fill colour rather than the node opacity, which the dock fades.
        if (m_underline) m_underline->setFillColor(theme::withAlpha(theme::NEON_CYAN, static_cast<GLubyte>(glow * 220)));

        if (m_icon && m_iconHolder) {
            float lift = m_hoverAlpha.get() * 1.5f * m_k;
            m_iconHolder->setPosition({m_width / 2, m_height * 0.62f + lift});
            m_iconHolder->setScale(m_iconScale.get() * (1.f - 0.06f * m_press.get()));
        }
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
        if (!this->isVisible() || popupOnTop() || !contains(this, touch->getLocation())) return false;
        m_pressed = true;
        m_press.to(1.f, 90, Easing::Out);
        return true;
    }

    void ccTouchCancelled(CCTouch*, CCEvent*) override {
        m_pressed = false;
        m_press.to(0.f, 200, Easing::OutQuint);
    }

    void ccTouchEnded(CCTouch* touch, CCEvent*) override {
        if (!m_pressed) return;
        m_pressed = false;
        m_press.to(0.f, 200, Easing::OutQuint);
        if (!contains(this, touch->getLocation())) return;
        m_flash.set(1.f);
        m_flash.to(0.f, 450, Easing::OutQuint);
        sfx::click(sfx::sound::DEFAULT_SELECT);
        if (m_action) m_action();
    }

protected:
    bool init(CCNode* icon, std::string const& label, std::string const& key, float k, bool accent,
              std::function<void()> action) {
        if (!CCNode::init()) return false;
        m_k = k;
        m_action = std::move(action);
        m_height = DOCK_HEIGHT * k;

        auto text = makeText(label, Weight::SemiBold, 9.5f * k);
        text->setColor(accent ? theme::rgb(theme::NEON_GREEN) : theme::TEXT);
        text->setAnchorPoint({0.5f, 0.5f});
        m_width = std::max(70.f * k, text->getScaledContentSize().width + 20.f * k);
        this->setContentSize({m_width, m_height});

        m_hover = RoundedBox::create({m_width - 4 * k, m_height - 8 * k}, 8 * k,
                                     theme::withAlpha(theme::TEXT, 22));
        m_hover->setBorder(1.f * k, theme::withAlpha(theme::TEXT, 40));
        m_hover->setPosition({m_width / 2, m_height / 2});
        m_hover->setOpacity(0);
        this->addChild(m_hover);

        if (icon) {
            fitInto(icon, 20 * k);
            icon->setAnchorPoint({0.5f, 0.5f});
            icon->setPosition({0, 0});
            // In a holder, so hover can pop the glyph without moving the slot.
            m_iconHolder = CCNode::create();
            m_iconHolder->setPosition({m_width / 2, m_height * 0.62f});
            m_iconHolder->addChild(icon);
            this->addChild(m_iconHolder, 1);
            m_icon = icon;
        }
        text->setPosition({m_width / 2, m_height * 0.24f});
        this->addChild(text, 1);
        m_text = text;

        m_underline = RoundedBox::create({m_width - 16 * k, 2.f * k}, k, theme::withAlpha(theme::NEON_CYAN, 0));
        m_underline->setAdditive(true);
        m_underline->setPosition({m_width / 2, m_height * 0.08f});
        this->addChild(m_underline, 2);

        if (!key.empty()) {
            auto keyLabel = makeText(key, Weight::Bold, 8.f * k);
            keyLabel->setColor(theme::rgb(theme::NEON_CYAN));
            keyLabel->setAnchorPoint({1, 1});
            keyLabel->setPosition({m_width - 8 * k, m_height - 4 * k});
            this->addChild(keyLabel, 2);
        }
        return true;
    }

private:
    float m_k = 1;
    float m_width = 0;
    float m_height = 0;
    std::function<void()> m_action;
    CCNode* m_icon = nullptr;
    CCNode* m_iconHolder = nullptr;
    CCLabelBMFont* m_text = nullptr;
    RoundedBox* m_hover = nullptr;
    RoundedBox* m_underline = nullptr;
    Tweened<float> m_hoverAlpha {0.f};
    Tweened<float> m_flash {0.f};
    Tweened<float> m_iconScale {1.f};
    Tweened<float> m_press {0.f};
    bool m_hovered = false;
    bool m_pressed = false;
};

BottomDock* BottomDock::create(float k) {
    auto ret = new BottomDock();
    if (ret->init(k)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool BottomDock::init(float k) {
    if (!CCNode::init()) return false;
    m_k = k;
    m_height = (DOCK_HEIGHT + DOCK_MARGIN * 2) * k;
    m_content = CCNode::create();
    this->addChild(m_content);

    // The reference's dock: a bevelled glass bar with a bright cyan outline.
    m_back = RoundedBox::plate({10, 10}, k, CORNER);
    m_back->setAnchorPoint({0, 0});
    m_content->addChild(m_back, -1);

    // Neon accent along the top edge of the glass, with the reference's gold
    // rule above it.
    auto glow = RoundedBox::create({10, 2 * k}, k, theme::withAlpha(theme::NEON_CYAN, 130));
    glow->setAnchorPoint({0, 0});
    glow->setID("dock-glow"_spr);
    m_content->addChild(glow, 0);
    auto trim = RoundedBox::create({10, 1.f * k}, 0, theme::withAlpha(theme::TEXT, 40));
    trim->setAnchorPoint({0, 0});
    trim->setID("dock-trim"_spr);
    m_content->addChild(trim, 0);

    this->setAnchorPoint({0.5f, 0});
    this->setVisible(false);
    this->scheduleUpdate();
    return true;
}

void BottomDock::add(Item item) {
    auto button = DockButton::create(item.icon, item.label, item.key, m_k, item.accent, std::move(item.action));
    m_content->addChild(button, 1);
    m_core.push_back(button);
    layout();
}

void BottomDock::addExternal(CCNode* icon, std::string const& tooltip, std::function<void()> action) {
    if (m_mods.empty()) {
        m_divider = CCNode::create();
        auto line = RoundedBox::create({1.5f, m_height - 24 * m_k}, 0, theme::withAlpha(theme::GLASS_BORDER, 55));
        line->setPosition({0, 0});
        m_divider->addChild(line);
        m_content->addChild(m_divider, 1);
    }
    auto button = DockButton::create(icon, tooltip.empty() ? "MOD" : tooltip, "", m_k, false, std::move(action));
    m_content->addChild(button, 1);
    m_mods.push_back(button);
    layout();
}

void BottomDock::layout() {
    if (m_core.empty()) return;
    float gap = 4 * m_k;
    float pad = 12 * m_k;
    float width = pad;
    for (auto b : m_core) {
        b->setPosition({width, DOCK_MARGIN * m_k});
        width += b->desiredWidth() + gap;
    }
    if (!m_mods.empty()) {
        width += 8 * m_k;
        if (m_divider) {
            m_divider->setPosition({width, DOCK_MARGIN * m_k});
            if (auto line = typeinfo_cast<CCNode*>(m_divider->getChildren()->firstObject())) {
                line->setPosition({0, DOCK_HEIGHT * m_k / 2});
            }
        }
        width += 8 * m_k;
        for (auto b : m_mods) {
            b->setPosition({width, DOCK_MARGIN * m_k});
            width += b->desiredWidth() + gap;
        }
    }
    width += pad - gap;

    auto win = CCDirector::sharedDirector()->getWinSize();
    // Many mods means many tray buttons. Rather than run off the screen (or
    // cover the core slots), shrink the whole dock just enough to fit.
    float maxWidth = std::max(160 * m_k, win.width - 16 * m_k);
    float scale = width > maxWidth ? maxWidth / width : 1.f;
    m_width = width * scale;
    this->setContentSize({m_width, m_height});
    this->setPosition({win.width / 2, 0});
    m_content->setContentSize({width, m_height});
    m_content->setScale(scale);
    m_content->setPosition({(width - width * scale) / 2, 0});
    m_back->setContentSize({width, DOCK_HEIGHT * m_k});
    m_back->setPosition({0, DOCK_MARGIN * m_k});
    float top = DOCK_MARGIN * m_k + DOCK_HEIGHT * m_k;
    if (auto glow = m_content->getChildByID("dock-glow"_spr)) {
        glow->setContentSize({width - 40 * m_k, glow->getContentSize().height});
        glow->setPosition({20 * m_k, top - 2 * m_k});
    }
    if (auto trim = m_content->getChildByID("dock-trim"_spr)) {
        trim->setContentSize({width * 0.22f, trim->getContentSize().height});
        trim->setPosition({width / 2, top + 2 * m_k});
    }
}

void BottomDock::press(size_t index) {
    if (index >= m_core.size()) return;
    m_core[index]->trigger();
}

void BottomDock::show() {
    if (m_core.empty()) return;
    this->setVisible(true);
    m_offset.to(0.f, 400, Easing::OutQuint);
    m_alpha.to(1.f, 300, Easing::OutQuint);
}

void BottomDock::hide() {
    m_offset.to(1.f, 300, Easing::OutQuint);
    m_alpha.to(0.f, 300, Easing::OutQuint);
}

void BottomDock::update(float dt) {
    m_offset.update(dt);
    m_alpha.update(dt);
    auto win = CCDirector::sharedDirector()->getWinSize();
    this->setPosition({win.width / 2, -m_offset.get() * (m_height + 10 * m_k)});
    setOpacityDeep(m_content, static_cast<GLubyte>(std::clamp(m_alpha.get(), 0.f, 1.f) * 255));
    if (m_alpha.get() <= 0.001f && m_alpha.target() <= 0.f) this->setVisible(false);
}

} // namespace lazer
