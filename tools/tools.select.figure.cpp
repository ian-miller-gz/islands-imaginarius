// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.select.hpp"
#include "tools.shape.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Cell;
using PICTURE::Row;
using PICTURE::SIDE;

auto first(Wide count) -> Row {
  return count >= Wide(SIDE) ? ~Row{0} : (Row{1} << count) - 1;
}

auto cut(const PICTURE::Window &window, Cell corner) -> PICTURE::Rows {
  const auto &[from, to] = window;
  const Row across =
    ::first(to.x - corner.x) & ~::first(std::max<Wide>(from.x - corner.x, 0));
  const Wide north = std::max<Wide>(from.y - corner.y, 0);
  const Wide south = std::min<Wide>(to.y - corner.y, SIDE);
  PICTURE::Rows rows{};
  std::fill(rows.begin() + north, rows.begin() + south, across);
  return rows;
}

}  // namespace

auto PHOTO::TOOLS::SELECT::rectangle(const Box &box, PICTURE::Size size)
  -> PICTURE::Mask {
  const Wide east = box.x + Wide(box.w), south = box.y + Wide(box.h);
  const PICTURE::Window window{
    {std::max<Wide>(box.x, 0), std::max<Wide>(box.y, 0)},
    {std::min(east, Wide(size.w)), std::min(south, Wide(size.h))}};
  const Vector<Whole> tiles = PICTURE::met(size, window);
  PICTURE::Mask mask{size, {}};
  mask.tiles.reserve(tiles.size());
  for (const Whole tile : tiles)
    mask.tiles.emplace(tile, ::cut(window, PICTURE::corner(size, tile)));
  return mask;
}

auto PHOTO::TOOLS::SELECT::ellipse(const Box &box, PICTURE::Size size)
  -> PICTURE::Mask {
  return SHAPE::mask(
    SHAPE::Ellipse{{box.x, box.y, box.w, box.h}, {.filled = true}}, size);
}
