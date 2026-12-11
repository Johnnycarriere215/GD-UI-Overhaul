#pragma once

namespace lazer::wheel {

// The mouse wheel in the mod's own screens. Volumes keep their own controls
// (the top bar and GD's options): the wheel never changes one.
//
// A scroll view that used a wheel event marks it, so the level select's
// fallback leaves it alone. Phones have no wheel; there this does nothing.

void markWheelHandled();

} // namespace lazer::wheel
