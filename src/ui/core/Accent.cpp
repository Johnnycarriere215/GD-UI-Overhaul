#include "Theme.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    lazer::theme::applyAccent();
}
