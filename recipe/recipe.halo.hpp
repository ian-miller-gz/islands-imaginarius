// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cmath>

#include "recipe.hpp"

namespace PHOTO::RECIPE {

constexpr auto grown(const PICTURE::Window &window, Whole by)
  -> PICTURE::Window {
  const Integer more = Integer(by);
  return {
    {window.from.x - more, window.from.y - more},
    {window.to.x + more, window.to.y + more}};
}

inline auto shortened(Float length, Whole level) -> Whole {
  return Whole(std::lround(length / Float(Whole{1} << level)));
}

}  // namespace PHOTO::RECIPE
