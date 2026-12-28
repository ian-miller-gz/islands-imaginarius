// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "sample.rules.hpp"
#include "sample.scene.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::SAMPLE;

constexpr Light UPPER = {255, 246, 224}, LOWER = {250, 158, 122};

auto within(const Window &window, Cell cell) -> Flag {
  return cell.x >= window.from.x && cell.x < window.to.x &&
         cell.y >= window.from.y && cell.y < window.to.y;
}

auto shone(const Window &box, const Window &room, Cell from) -> Tile {
  const Float deep = Float(std::max<Wide>(box.to.y - box.from.y, 1));
  Pixels pixels{};
  for (Whole at = 0; at < pixels.size(); ++at) {
    const Cell cell = {from.x + Wide(at % SIDE), from.y + Wide(at / SIDE)};
    if (!::within(room, cell)) continue;
    const Float part = (Float(cell.y - box.from.y) + 0.5f) / deep;
    pixels[at] = rounded(mixed(::UPPER, ::LOWER, std::clamp(part, 0.0f, 1.0f)));
  }
  return PICTURE::tile(pixels);
}

}  // namespace

auto PHOTO::SAMPLE::glowing(Size size, const Window &box, const Window &room)
  -> Tiles {
  Vector<Tile> table(PICTURE::tiles(size));
  const Window held = {
    {std::max<Wide>(room.from.x, 0), std::max<Wide>(room.from.y, 0)},
    {std::min<Wide>(room.to.x, Wide(size.w)),
     std::min<Wide>(room.to.y, Wide(size.h))}};
  constexpr Wide WIDE = Wide(SIDE);
  for (Whole tile = 0; tile < table.size(); ++tile) {
    const Cell from = corner(size, tile);
    const Flag met = from.x < held.to.x && from.x + WIDE > held.from.x &&
                     from.y < held.to.y && from.y + WIDE > held.from.y;
    if (met) table[tile] = ::shone(box, held, from);
  }
  return {size, std::make_shared<const Vector<Tile>>(std::move(table))};
}
