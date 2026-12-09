#include "CommandPalette.hpp"

#include "../../audio/Sfx.hpp"
#include "../core/Text.hpp"
#include "../core/Theme.hpp"

#include <Geode/Geode.hpp>
#include <algorithm>
#include <cctype>

using namespace geode::prelude;

namespace lazer {

namespace {
    constexpr float PANEL_WIDTH = 640.f;
    constexpr float HEADER = 52.f;
    constexpr float INPUT_TOP = 52.f;
    constexpr float INPUT_H = 34.f;
    constexpr float ROW_HEIGHT = 40.f;
    constexpr float ROW_GAP = 4.f;
    constexpr float FOOTER = 34.f;
    constexpr float PAD = 18.f;

    std::string lower(std::string s) {
        for (auto& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    bool contains(CCNode* node, CCPoint world) {
        auto local = node->convertToNodeSpace(world);
        auto size = node->getContentSize();
        return local.x >= 0 && local.y >= 0 && local.x <= size.width && local.y <= size.height;
    }

    ccColor4B toneColor(CommandPalette::Tone tone) {
        switch (tone) {
            case CommandPalette::Tone::Magenta: return theme::NEON_MAGENTA;
            case CommandPalette::Tone::Violet: return theme::NEON_VIOLET;
            case CommandPalette::Tone::Green: return theme::NEON_GREEN;
            case CommandPalette::Tone::Cyan:
            default: return theme::NEON_CYAN;
        }
    }
}

CommandPalette* CommandPalette::create(std::vector<Item> items) {
    auto ret = new CommandPalette();
    if (ret->init(std::move(items))) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool CommandPalette::init(std::vector<Item> items) {
    if (!CCNode::init()) return false;
    m_items = std::move(items);
    auto win = CCDirector::sharedDirector()->getWinSize();
    this->setContentSize(win);
    this->setAnchorPoint({0, 0});

    // Scale the card down on short screens so every command stays reachable
    // without a scroll view (the input keeps a usable size on phones).
    float rows = static_cast<float>(std::max<size_t>(1, m_items.size()));
    m_k = std::clamp(std::min(unitScale(), (win.height * 0.84f) / (140.f + 44.f * rows)), 0.78f, 2.f);

    m_dim = CCLayerColor::create({4, 5, 14, 185}, win.width, win.height);
    this->addChild(m_dim);

    m_panelW = std::min(PANEL_WIDTH * m_k, win.width - 40 * m_k);
    m_panel = CCNode::create();
    m_panel->setContentSize({m_panelW, 10});
    // Anchored at its top edge, so growing the list extends downwards.
    m_panel->setAnchorPoint({0.5f, 1.f});
    m_panel->setPosition({win.width / 2, win.height * 0.68f});
    this->addChild(m_panel, 1);

    auto bg = RoundedBox::create({m_panelW, 10}, 16 * m_k, theme::GLASS_DEEP);
    bg->setAnchorPoint({0, 1});
    bg->setBorder(1.f, theme::GLASS_BORDER);
    bg->setShadow(26 * m_k, {0, 0, 0, 150});
    bg->setID("palette-bg"_spr);
    m_panel->addChild(bg, 0);

    // Neon rule under the header: cyan fading into magenta.
    auto rule = RoundedBox::create({m_panelW - PAD * 2 * m_k, 2 * m_k}, m_k, theme::NEON_CYAN);
    rule->setAnchorPoint({0, 1});
    rule->setPosition({PAD * m_k, -HEADER * m_k});
    m_panel->addChild(rule, 1);
    auto ruleWarm = RoundedBox::create({(m_panelW - PAD * 2 * m_k) * 0.38f, 2 * m_k}, m_k, theme::NEON_MAGENTA);
    ruleWarm->setAnchorPoint({1, 1});
    ruleWarm->setPosition({m_panelW - PAD * m_k, -HEADER * m_k});
    m_panel->addChild(ruleWarm, 2);

    auto title = makeText("COMMAND PALETTE", Weight::Bold, 13 * m_k);
    title->setColor(theme::TEXT);
    title->setAnchorPoint({0, 1});
    title->setPosition({PAD * m_k, -15 * m_k});
    m_panel->addChild(title, 2);

    auto subtitle = makeText("SYNTHWAVE UI  ·  QUICK NAVIGATION", Weight::Regular, 7.5f * m_k);
    subtitle->setColor(theme::MUTED);
    subtitle->setAnchorPoint({0, 1});
    subtitle->setPosition({PAD * m_k, -32 * m_k});
    m_panel->addChild(subtitle, 2);

    // CTRL K keycap, top right.
    auto keycap = RoundedBox::create({54 * m_k, 18 * m_k}, 5 * m_k, theme::withAlpha(theme::NEON_MAGENTA, 26));
    keycap->setAnchorPoint({1, 0.5f});
    keycap->setBorder(1.f, theme::withAlpha(theme::NEON_MAGENTA, 130));
    keycap->setPosition({m_panelW - PAD * m_k, -25 * m_k});
    m_panel->addChild(keycap, 2);
    auto keyText = makeText("CTRL  K", Weight::SemiBold, 8 * m_k);
    keyText->setColor(theme::rgb(theme::NEON_MAGENTA));
    keyText->setPosition({27 * m_k, 9 * m_k});
    keycap->addChild(keyText);

    // Search field, sunk into the glass.
    auto inputBox = RoundedBox::create({m_panelW - PAD * 2 * m_k, INPUT_H * m_k}, 9 * m_k, theme::GLASS_ELEVATED);
    inputBox->setAnchorPoint({0, 1});
    inputBox->setBorder(1.f, theme::withAlpha(theme::NEON_CYAN, 46));
    inputBox->setPosition({PAD * m_k, -INPUT_TOP * m_k});
    m_panel->addChild(inputBox, 1);

    auto searchIcon = makeIcon(icon::SEARCH, 11 * m_k);
    searchIcon->setColor(theme::rgb(theme::NEON_CYAN));
    searchIcon->setAnchorPoint({0, 0.5f});
    searchIcon->setPosition({PAD * m_k + 13 * m_k, (-INPUT_TOP - INPUT_H / 2) * m_k});
    m_panel->addChild(searchIcon, 3);

    float inputW = m_panelW - PAD * 2 * m_k - 30 * m_k;
    m_input = TextInput::create(inputW / 0.8f, "type a command...", "outfit-regular.fnt"_spr);
    m_input->setCommonFilter(CommonFilter::Any);
    m_input->hideBG();
    m_input->setAlignment(Label::Alignment::Left);
    m_input->setScale(0.8f);
    m_input->setFontScale(0.32f);
    m_input->setPlaceholderScale(0.28f);
    m_input->setAnchorPoint({0, 1});
    m_input->setPosition({PAD * m_k + 28 * m_k, (-INPUT_TOP - 3) * m_k});
    m_input->setCallback([this](std::string const& text) {
        m_query = text;
        m_selected = 0;
        rebuild();
    });
    m_input->setEnterCallback([this](std::string const&) { runSelected(); });
    m_panel->addChild(m_input, 3);

    m_list = CCNode::create();
    m_list->setAnchorPoint({0, 1});
    m_panel->addChild(m_list, 1);

    m_empty = makeText("no commands match", Weight::Regular, 13 * m_k);
    m_empty->setColor(theme::MUTED);
    m_empty->setAnchorPoint({0.5f, 0.5f});
    m_empty->setVisible(false);
    m_panel->addChild(m_empty, 1);

    m_footerLine = RoundedBox::create({m_panelW - PAD * 2 * m_k, 1 * m_k}, 0, theme::withAlpha(theme::GLASS_BORDER, 80));
    m_footerLine->setAnchorPoint({0, 0});
    m_panel->addChild(m_footerLine, 1);

    m_footerHint = makeText("UP/DOWN  NAVIGATE     ENTER  RUN     ESC  CLOSE", Weight::Regular, 8 * m_k);
    m_footerHint->setColor(theme::MUTED);
    m_footerHint->setAnchorPoint({0, 0});
    m_panel->addChild(m_footerHint, 2);

    m_count = makeText("", Weight::SemiBold, 8 * m_k);
    m_count->setColor(theme::rgb(theme::NEON_CYAN));
    m_count->setAnchorPoint({1, 0});
    m_panel->addChild(m_count, 2);

    rebuild();
    this->setVisible(false);
    this->scheduleUpdate();
    return true;
}

void CommandPalette::applyFilter() {
    m_visible.clear();
    auto q = lower(m_query);
    for (size_t i = 0; i < m_items.size(); i++) {
        if (q.empty() || lower(m_items[i].label).find(q) != std::string::npos
            || lower(m_items[i].hint).find(q) != std::string::npos) {
            m_visible.push_back(i);
        }
    }
    if (m_selected >= m_visible.size()) m_selected = m_visible.empty() ? 0 : m_visible.size() - 1;
}

void CommandPalette::rebuild() {
    applyFilter();
    for (auto row : m_rows) row->removeFromParent();
    m_rows.clear();
    m_rowBgs.clear();

    float top = -(INPUT_TOP + INPUT_H + 12) * m_k;
    float rowW = m_panelW - PAD * 2 * m_k;
    for (size_t i = 0; i < m_visible.size(); i++) {
        auto const& item = m_items[m_visible[i]];
        bool selected = i == m_selected;
        auto tone = toneColor(item.tone);

        auto row = CCNode::create();
        row->setContentSize({rowW, ROW_HEIGHT * m_k});
        row->setAnchorPoint({0, 1});
        row->setPosition({PAD * m_k, top - i * (ROW_HEIGHT + ROW_GAP) * m_k});

        auto bg = RoundedBox::create({rowW, ROW_HEIGHT * m_k}, 9 * m_k,
            selected ? theme::withAlpha(tone, 30) : theme::GLASS_ELEVATED);
        bg->setAnchorPoint({0, 1});
        bg->setBorder(1.f, selected ? theme::withAlpha(tone, 150) : theme::withAlpha(theme::GLASS_BORDER, 44));
        row->addChild(bg, 0);
        m_rowBgs.push_back(bg);

        if (selected) {
            auto stripe = RoundedBox::create({3 * m_k, (ROW_HEIGHT - 14) * m_k}, 1.5f * m_k, tone);
            stripe->setAnchorPoint({0, 0.5f});
            stripe->setPosition({1.5f * m_k, ROW_HEIGHT * m_k / 2});
            row->addChild(stripe, 1);
        }

        if (item.icon) {
            auto tile = RoundedBox::create({24 * m_k, 24 * m_k}, 7 * m_k, theme::withAlpha(tone, 24));
            tile->setAnchorPoint({0.5f, 0.5f});
            tile->setPosition({26 * m_k, ROW_HEIGHT * m_k / 2});
            row->addChild(tile, 1);
            auto glyph = makeIcon(item.icon, 11 * m_k);
            glyph->setColor(theme::rgb(tone));
            glyph->setPosition({26 * m_k, ROW_HEIGHT * m_k / 2});
            row->addChild(glyph, 2);
        }
        auto label = makeText(item.label, Weight::SemiBold, 11.5f * m_k);
        label->setColor(selected ? theme::TEXT : theme::CONTENT2);
        label->setAnchorPoint({0, 0.5f});
        label->setPosition({46 * m_k, ROW_HEIGHT * m_k / 2});
        row->addChild(label, 2);
        if (!item.hint.empty()) {
            auto hint = makeText(item.hint, Weight::Regular, 8 * m_k);
            hint->setColor(selected ? theme::rgb(tone) : theme::MUTED);
            hint->setAnchorPoint({1, 0.5f});
            hint->setPosition({rowW - 14 * m_k, ROW_HEIGHT * m_k / 2});
            row->addChild(hint, 2);
        }
        m_list->addChild(row);
        m_rows.push_back(row);
    }

    float listH = m_visible.empty() ? 0 : m_visible.size() * (ROW_HEIGHT + ROW_GAP) * m_k;
    float height = (INPUT_TOP + INPUT_H + 14 + FOOTER) * m_k + listH;
    // Leave room for the footer even with no matches.
    if (m_visible.empty()) height += 46 * m_k;
    m_panel->setContentSize({m_panelW, height});

    auto win = CCDirector::sharedDirector()->getWinSize();
    float panelTop = std::min(win.height * 0.74f, win.height / 2 + height / 2);
    m_panelTop = std::max(height + 12 * m_k, panelTop);
    m_panel->setPositionY(m_panelTop);
    if (auto bg = m_panel->getChildByID("palette-bg"_spr)) bg->setContentSize({m_panelW, height});

    m_empty->setPosition({m_panelW / 2, (-INPUT_TOP - INPUT_H - 38) * m_k});
    m_empty->setVisible(m_visible.empty());

    // Footer sits on the bottom edge of the grown card.
    m_footerLine->setPosition({PAD * m_k, -height + 22 * m_k});
    m_footerHint->setPosition({PAD * m_k, -height + 8 * m_k});
    m_count->setPosition({m_panelW - PAD * m_k, -height + 8 * m_k});
    m_count->setString(fmt::format("{} COMMAND{}", m_visible.size(), m_visible.size() == 1 ? "" : "S").c_str());
}

void CommandPalette::open() {
    if (m_open) return;
    m_open = true;
    g_overlayOpen = true;
    this->setVisible(true);
    m_query.clear();
    m_selected = 0;
    if (m_input) {
        m_input->setString("");
        m_input->focus();
    }
    rebuild();
    m_alpha.set(0.f);
    m_alpha.to(1.f, 160, Easing::OutQuint);
    m_scale.set(0.96f);
    m_scale.to(1.f, 260, Easing::OutQuint);
    m_panel->setScale(m_scale.get());
    m_panel->setPositionY(m_panelTop + 10 * m_k);
}

void CommandPalette::close() {
    if (!m_open) return;
    m_open = false;
    g_overlayOpen = false;
    if (m_input) m_input->unfocus();
    this->removeFromParent();
}

bool CommandPalette::handleKey(enumKeyCodes key) {
    if (!m_open) return false;
    switch (key) {
        case KEY_Up:
            if (m_selected > 0) m_selected--;
            rebuild();
            return true;
        case KEY_Down:
            if (m_selected + 1 < m_visible.size()) m_selected++;
            rebuild();
            return true;
        case KEY_Enter:
        case KEY_NumEnter:
            runSelected();
            return true;
        case KEY_Escape:
            close();
            return true;
        default:
            return false;
    }
}

void CommandPalette::runSelected() {
    // Enter can reach both the text field's callback and the layer's key
    // handler; the first one closes the palette, the second must not fire the
    // action again (double scene transitions).
    if (!m_open) return;
    if (m_visible.empty() || m_selected >= m_visible.size()) return;
    auto action = m_items[m_visible[m_selected]].action;
    sfx::click(sfx::sound::DEFAULT_SELECT);
    close();
    if (action) action();
}

void CommandPalette::update(float dt) {
    if (!m_open) return;
    m_alpha.update(dt);
    m_scale.update(dt);
    float a = std::clamp(m_alpha.get(), 0.f, 1.f);
    m_dim->setOpacity(static_cast<GLubyte>(185 * a));
    m_panel->setScale(m_scale.get());
    m_panel->setPositionY(m_panelTop + (1.f - a) * 10 * m_k);

    // Mouse hover highlights a row, without stealing the keyboard selection.
    int hovered = -1;
    auto mouse = geode::cocos::getMousePos();
    for (size_t i = 0; i < m_rows.size(); i++) {
        if (contains(m_rows[i], mouse)) {
            hovered = static_cast<int>(i);
            break;
        }
    }
    if (hovered != m_hovered) {
        m_hovered = hovered;
        // Tint the row under the mouse without changing the keyboard selection.
        for (size_t i = 0; i < m_rowBgs.size() && i < m_visible.size(); i++) {
            if (static_cast<int>(i) == static_cast<int>(m_selected)) continue;
            auto tone = toneColor(m_items[m_visible[i]].tone);
            bool on = static_cast<int>(i) == hovered;
            m_rowBgs[i]->setFillColor(on ? theme::withAlpha(tone, 18) : theme::GLASS_ELEVATED);
            m_rowBgs[i]->setBorder(1.f, on ? theme::withAlpha(tone, 90) : theme::withAlpha(theme::GLASS_BORDER, 44));
        }
    }
}

void CommandPalette::onEnter() {
    CCNode::onEnter();
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

void CommandPalette::onExit() {
    if (m_open) g_overlayOpen = false;
    m_open = false;
    CCDirector::sharedDirector()->getTouchDispatcher()->removeDelegate(this);
    CCNode::onExit();
}

bool CommandPalette::ccTouchBegan(CCTouch* touch, CCEvent*) {
    if (!m_open) return false;
    auto loc = touch->getLocation();
    // The search box has its own input delegate.
    if (m_input && contains(m_input, loc)) return false;
    for (size_t i = 0; i < m_rows.size(); i++) {
        if (contains(m_rows[i], loc)) {
            m_selected = i;
            rebuild();
            return true;
        }
    }
    // Anywhere else: close.
    if (!contains(m_panel, loc)) {
        close();
        return true;
    }
    return true;
}

void CommandPalette::ccTouchEnded(CCTouch* touch, CCEvent*) {
    if (!m_open) return;
    auto loc = touch->getLocation();
    for (size_t i = 0; i < m_rows.size(); i++) {
        if (contains(m_rows[i], loc)) {
            m_selected = i;
            runSelected();
            return;
        }
    }
}

} // namespace lazer
