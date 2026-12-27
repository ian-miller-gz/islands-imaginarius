// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "dock.internal.hpp"

namespace {
constexpr Float NOTCH = 28;
}  // namespace

auto PHOTO::DOCK::scrolled(Float gone, Float turns, Float wanted, Float room)
  -> Float {
  return std::clamp(gone - turns * NOTCH, 0.f, std::max(0.f, wanted - room));
}
