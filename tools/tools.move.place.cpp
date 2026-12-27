// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>

#include "tools.move.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto walled(Integer from, Integer to, Whole picture, Integer by) -> Integer {
  const Integer least = std::min(from, from - to + 1);
  const Integer most = std::max(from, Integer(picture) - 1);
  return std::clamp(from + by, least, most) - from;
}

}  // namespace

auto PHOTO::TOOLS::MOVE::held(Integer x, Integer y, Flag straight) -> Cell {
  if (!straight) return {x, y};
  return std::abs(x) < std::abs(y) ? Cell{0, y} : Cell{x, 0};
}

auto PHOTO::TOOLS::MOVE::walled(Cell by, const Window &box, Size picture)
  -> Cell {
  return {
    ::walled(box.from.x, box.to.x, picture.w, by.x),
    ::walled(box.from.y, box.to.y, picture.h, by.y)};
}

auto PHOTO::TOOLS::MOVE::outermost(const Picture &picture, Whole layer)
  -> Whole {
  for (Whole turns = 0; turns < picture.layers.size(); ++turns) {
    const Whole group = PICTURE::layer(picture, layer).facts.group;
    if (group == 0 || place(picture, group) == NONE) return layer;
    layer = group;
  }
  return layer;
}
