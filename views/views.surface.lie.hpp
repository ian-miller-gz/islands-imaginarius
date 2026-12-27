// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../cartridge.hpp"

namespace PHOTO::VIEWS::SURFACE {

struct Lie {
  Float across = 1.0f, down = 0.0f;
  Float x = 0.0f, y = 0.0f;
  auto operator==(const Lie &) const -> Flag = default;
};

}  // namespace PHOTO::VIEWS::SURFACE
