#include "Toolbar.hpp"

#include "../../audio/Sfx.hpp"
#include "../core/Text.hpp"
#include "../core/Theme.hpp"

#include <Geode/Geode.hpp>
#include <algorithm>
#include <chrono>
#include <ctime>

using namespace geode::prelude;

namespace lazer {

namespace {
    // Toolbar.cs / ToolbarButton.cs, in osu!'s 768px-tall units.
    constexpr float TOOLBAR_HEIGHT = 46.f;
    constexpr float TRANSITION = 500.f;
    constexpr ccColor4B BG {28, 28, 30, 236};          // dark glass, neutral
    constexpr ccColor4B TOOLTIP_BG {22, 22, 24, 242};
    constexpr ccColor4B PILL_BG {23, 23, 25, 235};

    GLubyte toByte(float a) { return static_cast<GLubyte>(std::clamp(a, 0.f, 1.f) * 255.f); }

    auto const g_startTime = std::chrono::steady_clock::now();

    void fitInto(CCNode* node, float box) {
        auto size = node->getContentSize();
        float largest = std::max(size.width, size.height);
        if (largest > 0) node->setScale(box / largest);
    }

    void setOpacityDeep(CCNode* node, GLubyte o) {
        if (auto rgba = typeinfo_cast<CCRGBAProtocol*>(node)) rgba->setOpacity(o);
        for (auto child : CCArrayExt<CCNode*>(node->getChildren())) setOpacityDeep(child, o);
    }
}

// ---------------------------------------------------------------------------

CCSprite* snapshotNode(CCNode* node) {
    auto size = node->getContentSize();
    if (size.width <= 0 || size.height <= 0) return nullptr;

    auto rt = CCRenderTexture::create(int(std::ceil(size.width)), int(std::ceil(size.height)));
    if (!rt) return nullptr;

    auto pos = node->getPosition();
    float sx = node->getScaleX(), sy = node->getScaleY(), rot = node->getRotation();
    bool visible = node->isVisible();
    node->setPosition(node->isIgnoreAnchorPointForPosition() ? CCPointZero : node->getAnchorPointInPoints());
    node->setScale(1);
    node->setRotation(0);
    node->setVisible(true);

    rt->beginWithClear(0, 0, 0, 0);
    node->visit();
    rt->end();

    node->setPosition(pos);
    node->setScaleX(sx);
    node->setScaleY(sy);
    node->setRotation(rot);
    node->setVisible(visible);

    auto sprite = CCSprite::createWithTexture(rt->getSprite()->getTexture());
    sprite->setFlipY(true);
    return sprite;
}

// ---------------------------------------------------------------------------

ToolbarButton* ToolbarButton::create(CCNode* icon, std::string const& tooltip, float height,
                                     std::function<void()> action) {
    auto ret = new ToolbarButton();
    if (ret->init(icon, tooltip, height, std::move(action))) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool ToolbarButton::init(CCNode* icon, std::string const& tooltip, float height,
                         std::function<void()> action) {
    if (!CCNode::init()) return false;
    m_action = std::move(action);
    // Compact squares: the bar has to hold the tabs, the currency chips and
    // every gathered button at 1024x768 without any of them overlapping.
    CCSize size {height * 0.86f, height};
    this->setContentSize(size);
    this->setAnchorPoint({0, 0});

    m_hoverBg = RoundedBox::create(size, 6.f, theme::withAlpha(theme::TEXT, 22));
    m_hoverBg->setPosition(size / 2);
    m_hoverBg->setOpacity(0);
    this->addChild(m_hoverBg);

    if (icon) {
        fitInto(icon, height * 0.45f);
        icon->setAnchorPoint({0.5f, 0.5f});
        icon->setPosition(size / 2);
        this->addChild(icon, 1);
        m_icon = icon;
        m_iconBaseScale = icon->getScale();
    }

    // Tooltip hangs below the toolbar.
    if (!tooltip.empty()) {
        auto text = makeText(tooltip, Weight::SemiBold, height * 0.38f);
        auto textSize = text->getScaledContentSize();
        CCSize boxSize {textSize.width + height * 0.5f, height * 0.62f};
        auto box = RoundedBox::create(boxSize, height * 0.12f, TOOLTIP_BG);
        text->setPosition(boxSize / 2);
        box->addChild(text);
        box->setPosition({size.width / 2, -boxSize.height / 2 - height * 0.15f});
        m_tooltip = box;
        setOpacityDeep(m_tooltip, 0);
        this->addChild(m_tooltip, 2);
    }

    this->scheduleUpdate();
    return true;
}

void ToolbarButton::onEnter() {
    CCNode::onEnter();
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -131, true);
}

void ToolbarButton::onExit() {
    CCDirector::sharedDirector()->getTouchDispatcher()->removeDelegate(this);
    CCNode::onExit();
}

bool ToolbarButton::containsWorldPoint(CCPoint p) {
    auto local = this->convertToNodeSpace(p);
    auto size = this->getContentSize();
    return local.x >= 0 && local.y >= 0 && local.x <= size.width && local.y <= size.height;
}

// Only interactive while actually on screen.
bool ToolbarButton::interactive() {
    // Not under a GD popup. Our own overlays keep the toolbar, like osu!.
    bool visible = m_enabled && !popupOnTop();
    for (CCNode* n = this; n && visible; n = n->getParent()) visible = n->isVisible();
    return visible;
}

void ToolbarButton::update(float dt) {
    bool hovered = interactive() && containsWorldPoint(geode::cocos::getMousePos());
    if (hovered != m_hovered) {
        m_hovered = hovered;
        if (hovered) sfx::hover(sfx::sound::DEFAULT_HOVER);
        m_hoverAlpha.to(hovered ? 1.f : 0.f, 200, hovered ? Easing::OutQuint : Easing::None);
        m_iconScale.to(hovered ? 1.12f : 1.f, 220, hovered ? Easing::OutQuint : Easing::Out);
    }
    m_hoverAlpha.update(dt);
    m_flash.update(dt);
    m_iconScale.update(dt);

    // The glyph lifts a little under the pointer.
    if (m_icon) {
        m_icon->setScale(m_iconBaseScale * m_iconScale.get());
    }

    // Hover background, plus a brief white flash on click.
    auto hover = theme::withAlpha(theme::TEXT, 22);
    float flash = m_flash.get();
    m_hoverBg->setFillColor({
        static_cast<GLubyte>(hover.r + (255 - hover.r) * flash),
        static_cast<GLubyte>(hover.g + (255 - hover.g) * flash),
        static_cast<GLubyte>(hover.b + (255 - hover.b) * flash),
        static_cast<GLubyte>(hover.a + (100 - hover.a) * flash),
    });
    m_hoverBg->setOpacity(toByte(std::max(m_hoverAlpha.get(), flash)));
    if (m_tooltip) {
        float a = m_hoverAlpha.get();
        setOpacityDeep(m_tooltip, toByte(a));
        // Grows into place as it fades, instead of just appearing.
        m_tooltip->setScale(0.94f + 0.06f * a);
        // A button near a window edge would push the bubble off the screen.
        this->clampTooltip();
    }
}

// The bubble hangs below the button. If it would reach past a window edge, it
// slides back by the part that sticks out, and a gap stays at the edge.
void ToolbarButton::clampTooltip() {
    if (!m_tooltip) return;
    float half = m_tooltip->getContentSize().width * std::abs(m_tooltip->getScaleX()) * 0.5f;
    float edge = half + this->getContentSize().height * 0.15f;
    float window = CCDirector::sharedDirector()->getWinSize().width;
    float x = this->convertToWorldSpace(m_tooltip->getPosition()).x;
    // A bubble wider than the window has nowhere to slide: centre it.
    float want = edge * 2 <= window ? std::clamp(x, edge, window - edge) : window * 0.5f;
    m_tooltip->setPositionX(m_tooltip->getPositionX() + (want - x));
}

bool ToolbarButton::ccTouchBegan(CCTouch* touch, CCEvent*) {
    // Not m_hovered: touchscreens have no hover.
    if (!interactive() || !containsWorldPoint(touch->getLocation())) return false;
    m_pressed = true;
    return true;
}

void ToolbarButton::ccTouchEnded(CCTouch* touch, CCEvent*) {
    if (!m_pressed) return;
    m_pressed = false;
    if (!containsWorldPoint(touch->getLocation())) return;
    m_flash.set(1.f);
    m_flash.to(0.f, 500, Easing::OutQuint);
    sfx::click(sfx::sound::DEFAULT_SELECT);
    if (m_action) m_action();
}

// ---------------------------------------------------------------------------

// A navigation tab from the reference's header: an upper-case label in a
// bevelled chip with a cyan outline, lit gold while its page is open.
class ToolbarTab : public CCNode, public CCTouchDelegate {
public:
    static ToolbarTab* create(std::string const& label, float height, std::function<void()> action) {
        auto ret = new ToolbarTab();
        if (ret->init(label, height, std::move(action))) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    void setActive(bool on) {
        if (on == m_active) return;
        m_active = on;
        refresh();
    }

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
        bool hovered = interactive() && contains(geode::cocos::getMousePos());
        if (hovered != m_hovered) {
            m_hovered = hovered;
            if (hovered) sfx::hover(sfx::sound::DEFAULT_HOVER);
            refresh();
        }
        float before = m_flash.get();
        m_flash.update(dt);
        if (m_flash.get() != before) refresh();
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
        if (!interactive() || !contains(touch->getLocation())) return false;
        m_pressed = true;
        return true;
    }

    void ccTouchEnded(CCTouch* touch, CCEvent*) override {
        if (!m_pressed) return;
        m_pressed = false;
        if (!contains(touch->getLocation())) return;
        m_flash.set(1.f);
        m_flash.to(0.f, 420, Easing::OutQuint);
        sfx::click(sfx::sound::DEFAULT_SELECT);
        if (m_action) m_action();
    }

protected:
    bool init(std::string const& label, float height, std::function<void()> action) {
        if (!CCNode::init()) return false;
        m_action = std::move(action);
        m_height = height;

        auto text = makeText(label, Weight::SemiBold, height * 0.27f);
        float padX = height * 0.36f;
        m_width = text->getScaledContentSize().width + padX * 2;
        this->setContentSize({m_width, height});
        this->setAnchorPoint({0, 0});

        // A segmented-control segment: rounded, flat, no glow.
        m_bg = RoundedBox::create({m_width, height * 0.6f}, height * 0.3f, theme::withAlpha(theme::GLASS_DEEP, 90));
        m_bg->setAnchorPoint({0, 0.5f});
        m_bg->setPosition({0, height * 0.5f});
        this->addChild(m_bg);

        // Kept for the selected state's soft highlight; drawn as part of the
        // segment's fill now, so it stays invisible.
        m_underline = RoundedBox::create({m_width * 0.62f, 2.f}, 1.f, theme::withAlpha(theme::GOLD, 0));
        m_underline->setAnchorPoint({0.5f, 0.5f});
        m_underline->setPosition({m_width / 2, height * 0.5f - height * 0.31f + 1.f});
        this->addChild(m_underline, 2);

        m_label = text;
        m_label->setAnchorPoint({0.5f, 0.5f});
        m_label->setPosition({m_width / 2, height * 0.5f});
        this->addChild(m_label, 1);

        refresh();
        return true;
    }

    bool contains(CCPoint world) {
        auto local = this->convertToNodeSpace(world);
        auto size = this->getContentSize();
        return local.x >= 0 && local.y >= 0 && local.x <= size.width && local.y <= size.height;
    }

    // Only reactive while the bar is actually on screen, and not under a popup.
    bool interactive() {
        bool visible = !popupOnTop();
        for (CCNode* n = this; n && visible; n = n->getParent()) visible = n->isVisible();
        return visible;
    }

    // White for the open tab, grey for the rest, a soft white wash on hover:
    // the selected segment of a segmented control, not a neon tab.
    void refresh() {
        auto fill = m_active ? cocos2d::ccColor4B {255, 255, 255, 44}
            : m_hovered ? cocos2d::ccColor4B {255, 255, 255, 24}
                        : cocos2d::ccColor4B {255, 255, 255, 8};
        auto edge = m_active ? cocos2d::ccColor4B {255, 255, 255, 80}
            : m_hovered ? cocos2d::ccColor4B {255, 255, 255, 46}
                        : cocos2d::ccColor4B {255, 255, 255, 16};
        float flash = std::clamp(m_flash.get(), 0.f, 1.f);
        if (flash > 0.001f) {
            fill = theme::lerp(fill, {255, 255, 255, 110}, flash * 0.6f);
            edge = theme::lerp(edge, {255, 255, 255, 160}, flash * 0.5f);
        }
        m_bg->setFillColor(fill);
        m_bg->setBorder(1.f, edge);
        m_label->setColor(m_active || m_hovered ? theme::TEXT : theme::LIGHT1);
        m_underline->setFillColor({0, 0, 0, 0});
    }

private:
    float m_height = 0;
    float m_width = 0;
    std::function<void()> m_action;
    RoundedBox* m_bg = nullptr;
    RoundedBox* m_underline = nullptr;
    CCLabelBMFont* m_label = nullptr;
    Tweened<float> m_flash {0.f};
    bool m_active = false;
    bool m_hovered = false;
    bool m_pressed = false;
};

int Toolbar::addTab(std::string const& label, std::string const& tooltip, std::function<void()> action) {
    auto tab = ToolbarTab::create(label, m_height, std::move(action));
    if (!tab) return -1;
    if (!tooltip.empty()) tab->setID(tooltip.c_str());
    m_content->addChild(tab, 2);
    m_tabs.push_back(tab);
    layout();
    return int(m_tabs.size()) - 1;
}

// ---------------------------------------------------------------------------

Toolbar* Toolbar::create() {
    auto ret = new Toolbar();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool Toolbar::init() {
    if (!CCNode::init()) return false;
    auto win = CCDirector::sharedDirector()->getWinSize();
    m_height = TOOLBAR_HEIGHT * unitScale();
    this->setContentSize({win.width, m_height});

    m_content = CCNode::create();
    m_content->setContentSize({win.width, m_height});
    this->addChild(m_content);

    // Soft shadow under the bar (Toolbar.cs gradient). Hidden while a panel
    // sits under the bar, where osu! has no shadow at all (see update()).
    m_shadow = CCLayerGradient::create({0, 0, 0, 150}, {0, 0, 0, 0});
    m_shadow->setContentSize({win.width, m_height * 1.5f});
    m_shadow->setPosition({0, -m_height * 1.5f});
    m_content->addChild(m_shadow, -1);

    auto bg = CCLayerColor::create(BG);
    bg->setContentSize({win.width, m_height});
    m_content->addChild(bg, 0);

    // One hairline along the bottom edge: the bar reads as a sheet, not a strip
    // with neon trim.
    auto rule = CCLayerColor::create(theme::withAlpha(theme::TEXT, 22));
    rule->setContentSize({win.width, 1.f});
    m_content->addChild(rule, 1);

    // Currency chips, at the far right: a glyph and its count on a soft rounded
    // plate, the accent left to the glyph alone.
    m_stats = CCNode::create();
    constexpr char const* STAT_KEYS[5] {"6", "8", "12", "29", "14"};
    constexpr char const* STAT_ICONS[5] {icon::STAR, icon::COINS, icon::CIRCLE_NOTCH, icon::GEM, icon::BOLT};
    cocos2d::ccColor4B const STAT_TINTS[5] {
        theme::GOLD, theme::GOLD, theme::NEON_CYAN, theme::NEON_CYAN, theme::NEON_MAGENTA,
    };
    float pillH = m_height * 0.46f;
    float gap = m_height * 0.1f;
    float x = 0;
    for (int i = 0; i < 5; i++) {
        auto holder = CCNode::create();
        auto label = makeText("0", Weight::SemiBold, pillH * 0.52f);
        // Room for the widest count the chip will show (they refresh every
        // second), not the "0" it starts with: a long count used to run into
        // the chip beside it.
        auto widest = makeText("88.8M", Weight::SemiBold, pillH * 0.52f);
        float pillW = pillH * 0.72f + widest->getScaledContentSize().width + pillH * 0.45f;
        holder->setContentSize({pillW, pillH});
        holder->setPosition({x, 0});
        x += pillW + gap;
        auto pill = RoundedBox::create({pillW, pillH}, pillH / 2, PILL_BG);
        pill->setBorder(1.f, theme::withAlpha(theme::TEXT, 22));
        pill->setPosition({pillW / 2, pillH / 2});
        holder->addChild(pill);
        auto glyph = makeIcon(STAT_ICONS[i], pillH * 0.46f);
        glyph->setColor(theme::rgb(STAT_TINTS[i]));
        glyph->setPosition({pillH * 0.42f, pillH / 2});
        holder->addChild(glyph, 1);
        label->setColor(theme::TEXT);
        label->setAnchorPoint({0, 0.5f});
        label->setPosition({pillH * 0.72f, pillH / 2});
        holder->addChild(label, 1);
        m_stats->addChild(holder);
        m_pills[i] = {holder, label, STAT_KEYS[i]};
    }
    m_stats->setContentSize({x - gap, pillH});
    m_content->addChild(m_stats, 1);

    m_clock = makeText("00:00:00", Weight::SemiBold, m_height * 0.38f);
    m_clock->setAnchorPoint({1, 0.5f});
    m_clock->setColor(theme::TEXT);
    m_content->addChild(m_clock, 1);
    m_running = makeText("running 00:00:00", Weight::Regular, m_height * 0.24f);
    m_running->setAnchorPoint({1, 0.5f});
    m_running->setColor(theme::MUTED);
    m_content->addChild(m_running, 1);

    m_fps = makeText("60 FPS", Weight::SemiBold, m_height * 0.26f);
    m_fps->setAnchorPoint({1, 0.5f});
    m_fps->setColor(theme::MUTED);
    m_content->addChild(m_fps, 1);

    m_volume = makeText("VOL 100%", Weight::SemiBold, m_height * 0.26f);
    m_volume->setAnchorPoint({1, 0.5f});
    m_volume->setColor(theme::MUTED);
    m_content->addChild(m_volume, 1);

    // Quick search pill: a button that hands off to the level search.
    auto search = ToolbarButton::create(makeIcon(icon::SEARCH, 1), "", m_height, [this] {
        if (m_searchAction) m_searchAction();
    });
    CCSize searchSize {m_height * 3.6f, m_height * 0.62f};
    search->setContentSize(searchSize);
    for (auto child : CCArrayExt<CCNode*>(search->getChildren())) {
        if (auto box = typeinfo_cast<RoundedBox*>(child)) {
            box->setContentSize(searchSize);
            box->setPosition(searchSize / 2);
            box->setRadius(searchSize.height / 2);
        } else {
            child->setPosition({searchSize.height * 0.5f, searchSize.height / 2});
        }
    }
    auto searchText = makeText("Search", Weight::Regular, m_height * 0.26f);
    searchText->setAnchorPoint({0, 0.5f});
    searchText->setColor(theme::MUTED);
    searchText->setPosition({searchSize.height * 0.9f, searchSize.height / 2});
    search->addChild(searchText, 1);
    m_search = search;
    m_content->addChild(search, 2);

    this->setVisible(false);
    this->scheduleUpdate();
    updateStatus();
    this->layout();
    return true;
}

void Toolbar::setSearch(std::function<void()> action) {
    m_searchAction = std::move(action);
}

void Toolbar::addLeft(Item item) {
    auto b = ToolbarButton::create(item.icon, item.tooltip, m_height, std::move(item.action));
    m_content->addChild(b, 2);
    m_left.push_back(b);
    layout();
}

void Toolbar::addRight(Item item) {
    auto b = ToolbarButton::create(item.icon, item.tooltip, m_height, std::move(item.action));
    m_content->addChild(b, 2);
    m_right.push_back(b);
    layout();
}

void Toolbar::setUser(std::string const& name, CCNode* avatarNode, std::function<void()> action) {
    if (m_user) m_user->removeFromParent();

    // Avatar circle + name, as one wide toolbar button.
    auto holder = CCNode::create();
    float avatar = m_height * 0.62f;
    auto circle = RoundedBox::create({avatar, avatar}, avatar / 2, {70, 70, 70, 255});
    if (avatarNode) {
        // Fit into the circle; callers size it roughly, this makes it exact.
        auto s = avatarNode->getScaledContentSize();
        float side = std::max(s.width, s.height);
        if (side > 0) avatarNode->setScale(avatarNode->getScale() * avatar * 0.62f / side);
        avatarNode->setPosition(CCSize(avatar, avatar) / 2);
        circle->addChild(avatarNode);
    } else {
        auto glyph = makeIcon(icon::USER, avatar * 0.5f);
        glyph->setPosition(CCSize(avatar, avatar) / 2);
        circle->addChild(glyph);
    }
    auto text = makeText(name, Weight::SemiBold, m_height * 0.4f);
    text->setAnchorPoint({0, 0.5f});
    // Long usernames shouldn't push the whole right side off the toolbar.
    float maxName = std::min(m_height * 3.2f,
                             CCDirector::sharedDirector()->getWinSize().width * 0.14f);
    if (text->getScaledContentSize().width > maxName) {
        std::string shown = name;
        while (shown.size() > 1 && text->getScaledContentSize().width > maxName) {
            shown.pop_back();
            text->setString((shown + "...").c_str());
        }
    }

    float gap = m_height * 0.2f;
    CCSize size {avatar + gap + text->getScaledContentSize().width, avatar};
    holder->setContentSize(size);
    circle->setPosition({avatar / 2, avatar / 2});
    text->setPosition({avatar + gap, avatar / 2});
    holder->addChild(circle);
    holder->addChild(text);

    auto button = ToolbarButton::create(nullptr, "", m_height, std::move(action));
    // Widen the button to fit the user section.
    CCSize bsize {size.width + m_height * 0.6f, m_height};
    button->setContentSize(bsize);
    holder->setAnchorPoint({0.5f, 0.5f});
    holder->setPosition(bsize / 2);
    button->addChild(holder, 1);
    // The hover background was created at the default size; resize it.
    for (auto child : CCArrayExt<CCNode*>(button->getChildren())) {
        if (auto box = typeinfo_cast<RoundedBox*>(child)) {
            box->setContentSize(bsize);
            box->setPosition(bsize / 2);
        }
    }

    m_user = button;
    m_content->addChild(button, 2);
    layout();
}

// The bar is laid out in this priority order: the player badge, the gathered
// buttons (GD's own actions), the tab strip, then the optional extras (clock,
// FPS, volume, currency chips, search), which drop one by one when the row is
// crowded. Every width is measured before anything is placed, so no two
// blocks can overlap, and the row always starts from a non-negative x.
void Toolbar::layout() {
    auto win = CCDirector::sharedDirector()->getWinSize();
    float k = m_height / TOOLBAR_HEIGHT;
    float pad = m_height * 0.24f;

    // Left: the player badge, then any plain icon buttons, then the tab strip.
    float badgeW = 0;
    if (m_user) {
        badgeW = m_user->getContentSize().width + pad * 0.6f;
        m_user->setPosition({pad, 0});
    }
    float tabsLeft = pad + badgeW;
    for (auto b : m_left) {
        b->setPosition({tabsLeft, 0});
        tabsLeft += b->getContentSize().width;
    }

    const float tabGap = 5 * k;
    float tabsNatural = 0;
    for (auto tab : m_tabs) tabsNatural += tab->getContentSize().width + tabGap;
    if (!m_tabs.empty()) tabsNatural -= tabGap;
    float buttonsNatural = 0;
    for (auto b : m_right) buttonsNatural += b->getContentSize().width;

    // What the bar may show at all: the appearance settings, then the space
    // the row has.
    auto mod = Mod::get();
    bool wantClock = mod->getSettingValue<bool>("bar-clock");
    bool wantChips = mod->getSettingValue<bool>("bar-currencies");
    bool wantTabs = mod->getSettingValue<bool>("bar-tabs");
    bool showClock = m_clock != nullptr && wantClock;
    bool showVolume = m_volume != nullptr;
    bool showFps = m_fps != nullptr;
    bool showStats = m_stats != nullptr && wantChips;
    bool showSearch = m_search != nullptr;
    float clockW = std::max(m_clock->getScaledContentSize().width,
                            m_running->getScaledContentSize().width) + pad * 0.7f;
    float volumeW = m_volume->getScaledContentSize().width + pad * 0.6f;
    float fpsW = m_fps->getScaledContentSize().width + pad * 0.9f;
    float statsW = m_stats->getContentSize().width + pad * 0.4f;
    float searchW = m_search->getContentSize().width + pad * 0.4f;

    auto extras = [&] {
        return (showClock ? clockW : 0.f) + (showVolume ? volumeW : 0.f) + (showFps ? fpsW : 0.f)
            + (showStats ? statsW : 0.f) + (showSearch ? searchW : 0.f);
    };
    // What the bar cannot do without: the badge, 75% of the tabs, 60% of the
    // buttons (each still readable at that size), plus the side padding.
    auto needed = [&] {
        return pad * 2 + badgeW + tabsNatural * 0.75f + buttonsNatural * 0.6f + extras();
    };
    if (needed() > win.width) showClock = false;
    if (needed() > win.width) showFps = false;
    if (needed() > win.width) showVolume = false;
    if (needed() > win.width) showStats = false;
    if (needed() > win.width) showSearch = false;

    // The tabs get what the right cluster leaves, at no less than 75% of their
    // width; below that they would be unreadable, so they hide (the dock and
    // the palette still reach every page).
    // A gap before the right cluster too: the strip should not touch the clock
    // or the volume readout when it fills the row.
    float tabsRoom = std::max(0.f, win.width - pad * 2 - badgeW - buttonsNatural * 0.6f - extras() - pad * 1.2f);
    float tabScale = tabsNatural > 0 ? std::clamp(tabsRoom / tabsNatural, 0.f, 1.f) : 0.f;
    bool showTabs = wantTabs && !m_tabs.empty() && tabScale >= 0.75f;
    if (!showTabs) tabScale = 0.f;
    float tabsW = tabsNatural * tabScale;

    float buttonsRoom = std::max(0.f, win.width - pad * 2 - badgeW - tabsW - extras());
    float buttonScale = buttonsNatural > 0 ? std::clamp(buttonsRoom / buttonsNatural, 0.35f, 1.f) : 1.f;
    float buttonsW = buttonsNatural * buttonScale;
    // Last resort (a phone at 150% with a dockful of mod buttons): the buttons
    // shrink further rather than run under the tab strip. If even that doesn't
    // fit, they hide rather than pile up off the edge.
    float maxButtons = win.width - pad - extras() - tabsLeft;
    if (buttonsW > maxButtons) {
        buttonScale = maxButtons > 0 ? std::clamp(maxButtons / std::max(buttonsNatural, 1.f), 0.2f, 1.f) : 0.f;
        buttonsW = buttonsNatural * buttonScale;
    }

    // Place the right cluster left to right; it always fills to the right pad.
    float x = std::max(pad + badgeW, win.width - pad - extras() - buttonsW);
    m_clock->setVisible(showClock);
    m_running->setVisible(showClock);
    if (showClock) {
        m_clock->setPosition({x + clockW - pad * 0.35f, m_height * 0.64f});
        m_running->setPosition({x + clockW - pad * 0.35f, m_height * 0.26f});
        x += clockW;
    }
    m_volume->setVisible(showVolume);
    if (showVolume) {
        m_volume->setPosition({x + volumeW - pad * 0.3f, m_height * 0.5f});
        x += volumeW;
    }
    m_fps->setVisible(showFps);
    if (showFps) {
        m_fps->setPosition({x + fpsW - pad * 0.45f, m_height * 0.5f});
        x += fpsW;
    }
    m_search->setVisible(showSearch);
    if (showSearch) {
        m_search->setPosition({x + pad * 0.2f, (m_height - m_search->getContentSize().height) / 2});
        x += searchW;
    }
    for (auto b : m_right) {
        b->setVisible(buttonScale > 0.f);
        if (buttonScale <= 0.f) continue;
        b->setScale(buttonScale);
        b->setPosition({x, (m_height - m_height * buttonScale) / 2});
        x += b->getContentSize().width * buttonScale;
    }
    m_stats->setVisible(showStats);
    if (showStats) {
        m_stats->setPosition({x + pad * 0.2f, (m_height - m_stats->getContentSize().height) / 2});
        x += statsW;
    }
    m_rightEdge = x;

    // Tabs, from the badge to the right cluster.
    float tx = tabsLeft;
    for (auto tab : m_tabs) {
        tab->setVisible(showTabs);
        if (!showTabs) continue;
        tab->setScale(tabScale);
        tab->setPosition({tx, (m_height - m_height * tabScale) / 2});
        tx += (tab->getContentSize().width + tabGap) * tabScale;
    }
}

void Toolbar::updateStatus() {
    auto gsm = GameStatsManager::sharedState();
    for (auto& pill : m_pills) {
        if (!pill.label) continue;
        int value = gsm ? gsm->getStat(pill.key) : 0;
        auto text = fmt::format("{}", value);
        if (text.size() > 7) {
            // 12.3M style, so a pill never overflows.
            pill.label->setString(fmt::format("{:.1f}M", value / 1'000'000.f).c_str());
        } else {
            pill.label->setString(text.c_str());
        }
    }
    float volume = GameManager::get() ? GameManager::get()->m_bgVolume : 1.f;
    m_volume->setString(fmt::format("VOL {:.0f}%", std::clamp(volume, 0.f, 1.f) * 100.f).c_str());

    float dt = CCDirector::sharedDirector()->getActualDeltaTime();
    if (dt > 0.0001f) m_fpsAverage = m_fpsAverage * 0.8f + (1.f / dt) * 0.2f;
    m_fps->setString(fmt::format("{:.0f} FPS", m_fpsAverage).c_str());
    this->layout();
}

void Toolbar::show() {
    this->setVisible(true);
    m_offset.to(0, TRANSITION, Easing::OutQuint);
    m_alpha.to(1, TRANSITION / 2, Easing::OutQuint);
}

void Toolbar::hide() {
    m_offset.to(1, TRANSITION, Easing::OutQuint);
    m_alpha.to(0, TRANSITION, Easing::OutQuint);
}

void Toolbar::update(float dt) {
    m_offset.update(dt);
    m_alpha.update(dt);

    // Light the tab of the page that is open right now.
    if (m_activeTabProvider) {
        int active = m_activeTabProvider();
        if (active != m_activeTab) {
            m_activeTab = active;
            for (size_t i = 0; i < m_tabs.size(); i++) m_tabs[i]->setActive(int(i) == active);
        }
    }

    auto win = CCDirector::sharedDirector()->getWinSize();
    m_content->setPosition({0, win.height - m_height + m_offset.get() * m_height * 2.5f});
    if (m_alpha.get() <= 0.001f && m_alpha.target() <= 0) this->setVisible(false);

    // osu!'s overlays start below the toolbar, which draws nothing over them at
    // rest: its gradient only shows while the bar is hovered, fading in over
    // 2500 ms and out over 200 (ToolbarBackground.updateState). Over the plain
    // menu ours stays as it was; over a panel it follows osu!.
    auto mouse = geode::cocos::getMousePos();
    bool hovered = m_offset.get() < 0.5f && mouse.y >= win.height - m_height;
    bool shown = hovered || !(m_covered && m_covered());
    if (shown != m_shadowShown) {
        m_shadowShown = shown;
        if (shown) m_shadowAlpha.to(1, hovered ? 2500 : 200, Easing::OutQuint);
        else m_shadowAlpha.to(0, 200, Easing::OutQuint);
    }
    m_shadowAlpha.update(dt);
    m_shadow->setOpacity(toByte(m_shadowAlpha.get()));

    // Clock: wall time plus how long the game has been running.
    auto now = std::time(nullptr);
    std::tm local {};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%H:%M:%S", &local);
    m_clock->setString(buf);

    auto running = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - g_startTime).count();
    std::snprintf(buf, sizeof(buf), "running %02lld:%02lld:%02lld",
                  (long long)running / 3600, (long long)running / 60 % 60, (long long)running % 60);
    m_running->setString(buf);

    // FPS, volume and currencies once in a while, not every frame.
    m_statusAge += dt;
    if (m_statusAge >= 1.f) {
        m_statusAge = 0.f;
        updateStatus();
    }
}

} // namespace lazer
