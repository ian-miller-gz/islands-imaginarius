// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "posed.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto PHOTO::VIEWS::POSED::tiled(const PICTURE::Window &window)
  -> PICTURE::Window {
  const Integer side = PICTURE::SIDE;
  return {
    {window.from.x / side * side, window.from.y / side * side},
    {(window.to.x + side - 1) / side * side,
     (window.to.y + side - 1) / side * side}};
}

auto PHOTO::VIEWS::POSED::holds(
  const PICTURE::Window &one, const PICTURE::Window &other) -> Flag {
  return one.from.x <= other.from.x && one.from.y <= other.from.y &&
         one.to.x >= other.to.x && one.to.y >= other.to.y;
}

auto PHOTO::VIEWS::POSED::seen(const SURFACE::Sight &sight, Whole level)
  -> PICTURE::Window {
  const Integer block = Integer(1) << (level - sight.level);
  const auto &[from, to] = sight.window;
  return tiled(
    {{from.x / block, from.y / block},
     {(to.x + block - 1) / block, (to.y + block - 1) / block}});
}

auto PHOTO::VIEWS::POSED::tiles(const PICTURE::Window &window) -> Whole {
  const Integer side = PICTURE::SIDE;
  const Integer across = (window.to.x - window.from.x) / side;
  const Integer down = (window.to.y - window.from.y) / side;
  return Whole(std::max(across * down, Integer{1}));
}
