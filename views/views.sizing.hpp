// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../viewport.hpp"

namespace PHOTO::VIEWS::SIZING {

struct Pulled {
  Float size = 0, hardness = 0;
  auto operator==(const Pulled &) const -> Flag = default;
};

auto pulled(const Pulled &from, VIEWPORT::Point by, Float scale) -> Pulled;

void feed(const std::optional<VIEWPORT::Point> &by);

struct Rest {
  Flag stands = false;
  Whole region = 0;
  VIEWPORT::Point at;
};

namespace GET {

auto standing() -> Flag;

auto rest() -> const Rest &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::SIZING
