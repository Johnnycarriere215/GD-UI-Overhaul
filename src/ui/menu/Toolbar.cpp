#include "Toolbar.hpp"

#include "../../audio/Sfx.hpp"
#include "../core/Text.hpp"
#include "../core/Theme.hpp"

#include <Geode/Geode.hpp>
#include <chrono>
#include <ctime>

using namespace geode::prelude;

namespace lazer {

namespace {
    // Toolbar.cs / ToolbarButton.cs, in osu!'s 768px-tall units.
    constexpr float TOOLBAR_HEIGHT = 46.f;
    constexpr float TRANSITION = 500.f;
    constexpr ccColor4B BG {15, 18, 32, 226};          // dark glass
    constexpr ccColor4B TOOLTIP_BG {9, 11, 22, 240};
    constexpr ccColor4B PILL_BG {22, 27, 46, 220};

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
    CCSize size {height * 1.1f, height};
    this->setContentSize(size);
    this->setAnchorPoint({0, 0});

    m_hoverBg = RoundedBox::create(size, 0, theme::withAlpha(theme::NEON_CYAN, 46));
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
    auto hover = theme::withAlpha(theme::NEON_CYAN, 46);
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
    }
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

    // Neon rule along the bottom edge of the glass, with a thin gold line
    // just above it (the reference's tab bar trim).
    auto rule = CCLayerColor::create(theme::withAlpha(theme::NEON_CYAN, 160));
    rule->setContentSize({win.width, 1.f});
    m_content->addChild(rule, 1);
    auto goldRule = CCLayerColor::create(theme::withAlpha(theme::GOLD, 70));
    goldRule->setContentSize({win.width, 1.f});
    goldRule->setPosition({0, 3.f});
    m_content->addChild(goldRule, 1);

    // Currency pills, left of the search bar.
    m_stats = CCNode::create();
    constexpr char const* STAT_KEYS[5] {"6", "8", "12", "29", "14"};
    constexpr char const* STAT_ICONS[5] {icon::STAR, icon::COINS, icon::CIRCLE_NOTCH, icon::GEM, icon::BOLT};
    float pillW = m_height * 1.55f;
    float pillH = m_height * 0.44f;
    float gap = m_height * 0.12f;
    for (int i = 0; i < 5; i++) {
        auto holder = CCNode::create();
        holder->setContentSize({pillW, pillH});
        holder->setPosition({i * (pillW + gap), 0});
        auto pill = RoundedBox::create({pillW, pillH}, pillH / 2, PILL_BG);
        pill->setBorder(1.f, theme::withAlpha(theme::GLASS_BORDER, 46));
        pill->setPosition({pillW / 2, pillH / 2});
        holder->addChild(pill);
        auto glyph = makeIcon(STAT_ICONS[i], pillH * 0.5f);
        glyph->setColor(theme::rgb(theme::NEON_CYAN));
        glyph->setPosition({pillH * 0.55f, pillH / 2});
        holder->addChild(glyph, 1);
        auto label = makeText("0", Weight::SemiBold, pillH * 0.5f);
        label->setAnchorPoint({0, 0.5f});
        label->setPosition({pillH * 0.95f, pillH / 2});
        holder->addChild(label, 1);
        m_stats->addChild(holder);
        m_pills[i] = {holder, label, STAT_KEYS[i]};
    }
    m_stats->setContentSize({5 * pillW + 4 * gap, pillH});
    m_content->addChild(m_stats, 1);

    m_clock = makeText("00:00:00", Weight::SemiBold, m_height * 0.38f);
    m_clock->setAnchorPoint({1, 0.5f});
    m_clock->setColor(theme::rgb(theme::NEON_CYAN));
    m_content->addChild(m_clock, 1);
    m_running = makeText("running 00:00:00", Weight::Regular, m_height * 0.24f);
    m_running->setAnchorPoint({1, 0.5f});
    m_running->setColor(theme::rgb(theme::NEON_MAGENTA));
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
    CCSize searchSize {m_height * 5.1f, m_height * 0.62f};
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
    auto searchText = makeText("[Ctrl+F]  Search levels...", Weight::Regular, m_height * 0.26f);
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

void Toolbar::layout() {
    auto win = CCDirector::sharedDirector()->getWinSize();
    float k = m_height / TOOLBAR_HEIGHT;
    float pad = m_height * 0.24f;
    // Two tiers: at 1080p the currency pills and session timer give way but
    // the search stays; on a phone the search goes too.
    bool narrow = win.width < 1500 * k;
    bool veryNarrow = win.width < 1150 * k;

    // Left: profile badge, currencies, then the menu's own buttons.
    float x = pad;
    if (m_user) {
        m_user->setPosition({x, 0});
        x += m_user->getContentSize().width + pad;
    }
    if (m_stats) {
        m_stats->setVisible(!narrow);
        if (!narrow) {
            m_stats->setPosition({x, (m_height - m_stats->getContentSize().height) / 2});
            x += m_stats->getContentSize().width + pad;
        }
    }
    for (auto b : m_left) {
        b->setPosition({x, 0});
        x += b->getContentSize().width;
    }
    float leftEnd = x;

    bool showSearch = m_search && !veryNarrow;
    float searchW = showSearch ? m_search->getContentSize().width + pad : 0;
    float buttonsW = 0;
    for (auto b : m_right) buttonsW += b->getContentSize().width;

    // Right: clock, volume, FPS, search, then the gathered buttons. Each optional
    // block is dropped (FPS first, then volume, then clock) when the row would
    // collide with the left side. This is what keeps 1024x768 and 150%-scaled
    // phones from drawing the right side over the dock buttons.
    float clockW = std::max(m_clock->getScaledContentSize().width,
                            m_running->getScaledContentSize().width) + pad;
    float volumeW = m_volume->getScaledContentSize().width + pad;
    float fpsW = m_fps->getScaledContentSize().width + pad * 1.2f;

    bool showClock = true;
    bool showVolume = !veryNarrow;
    bool showFps = !veryNarrow;
    float budget = win.width - pad - leftEnd - searchW - buttonsW - pad;
    auto metricsWidth = [&] {
        return (showClock ? clockW : 0.f) + (showVolume ? volumeW : 0.f) + (showFps ? fpsW : 0.f);
    };
    if (metricsWidth() > budget && showFps) showFps = false;
    if (metricsWidth() > budget && showVolume) showVolume = false;
    if (metricsWidth() > budget && showClock) showClock = false;

    float right = win.width - pad;
    m_clock->setVisible(showClock);
    m_running->setVisible(showClock && !narrow);
    if (showClock) {
        m_clock->setPosition({right, m_height * 0.64f});
        m_running->setPosition({right, m_height * 0.26f});
        right -= clockW;
    }
    m_volume->setVisible(showVolume);
    if (showVolume) {
        m_volume->setPosition({right, m_height * 0.5f});
        right -= volumeW;
    }
    m_fps->setVisible(showFps);
    if (showFps) {
        m_fps->setPosition({right, m_height * 0.5f});
        right -= fpsW;
    }

    if (m_search) {
        m_search->setVisible(showSearch);
        if (showSearch) {
            right -= m_search->getContentSize().width;
            m_search->setPosition({right, (m_height - m_search->getContentSize().height) / 2});
            right -= pad;
        }
    }

    // Last resort for a toolbar packed with mod buttons (dock disabled): shrink
    // the button row uniformly instead of letting it overlap the profile.
    float room = right - leftEnd - pad * 0.5f;
    float scale = 1.f;
    if (buttonsW > 0 && buttonsW > room) {
        scale = std::clamp(room / buttonsW, 0.35f, 1.f);
    }
    for (auto it = m_right.rbegin(); it != m_right.rend(); ++it) {
        float width = (*it)->getContentSize().width * scale;
        right -= width;
        (*it)->setScale(scale);
        (*it)->setPosition({right, (m_height - m_height * scale) / 2});
    }
    m_rightEdge = right;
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
