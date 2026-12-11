// The mouse wheel in the mod's own screens. GD's mouse dispatcher feeds only
// its newest delegate, and GD's song widget (or a mod extending it) can take
// the wheel first: a scroll that nothing in the screen used still moves the
// level select's list, so a stray spin never lands on a volume.

#include "WheelRouting.hpp"

#include "../core/Theme.hpp"
#include "../select/SongSelect.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace {
    // A scroll view used this wheel event.
    bool g_wheelHandled = false;
}

namespace lazer::wheel {

void markWheelHandled() { g_wheelHandled = true; }

} // namespace lazer::wheel

#if defined(GEODE_IS_WINDOWS) || defined(GEODE_IS_MACOS)

#include <Geode/modify/CCMouseDispatcher.hpp>

namespace {
    // The level select on screen, if that's the screen we're on. It is the one
    // screen whose list the wheel always moves, so it is also the only fallback.
    lazer::SongSelect* levelSelect() {
        auto scene = CCDirector::sharedDirector()->getRunningScene();
        if (!scene || typeinfo_cast<CCTransitionScene*>(scene)) return nullptr;
        for (auto child : CCArrayExt<CCNode*>(scene->getChildren())) {
            if (auto select = typeinfo_cast<lazer::SongSelect*>(child)) return select;
        }
        return nullptr;
    }
}

class $modify(LazerWheelRouting, CCMouseDispatcher) {
    bool dispatchScrollMSG(float y, float x) {
        g_wheelHandled = false;
        bool result = CCMouseDispatcher::dispatchScrollMSG(y, x);
        // In song select, a wheel nothing took moves its list, even when another
        // delegate (GD's song widget) got it first. A popup on top keeps its own
        // list, and song select itself guards against the overlays.
        if (lazer::popupOnTop() || g_wheelHandled) return result;
        if (auto select = levelSelect()) select->scrollWheel(y, x);
        return result;
    }
};

#endif
