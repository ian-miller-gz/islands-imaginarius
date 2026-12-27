// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "../picture.hpp"

namespace PHOTO::COMPOSITE {

using Mix = void (*)(
  const PICTURE::Strip &under, const PICTURE::Strip &top, PICTURE::Strip &made);

struct Mode {
  PICTURE::Blend blend = PICTURE::NORMAL;
  STRING::Hot name = "";
  Whole group = 0;
  STRING::Hot key = "";
  Mix mix = nullptr;
};

constexpr Whole BATCH = 4 * PICTURE::SIDE;

constexpr Whole MODES = 28;

constexpr PICTURE::Blend GRAINED = PICTURE::DISSOLVE;

auto modes() -> const std::array<Mode, MODES> &;

}  // namespace PHOTO::COMPOSITE
