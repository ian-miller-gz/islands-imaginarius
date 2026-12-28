// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "picture.grid.hpp"

namespace {
using namespace PHOTO;

constexpr Wide STEP = PICTURE::SIDE;

auto counted(Whole side) -> Whole {
  return (side + PICTURE::SIDE - 1) / PICTURE::SIDE;
}

auto held(Wide value, Whole most) -> Wide {
  return std::clamp<Wide>(value, 0, Wide(most));
}

}  // namespace

auto PHOTO::PICTURE::fits(Size size) -> Flag {
  const auto &[w, h] = size;
  return w > 0 && h > 0 && w <= MOST && h <= MOST && w * h <= AREA;
}

auto PHOTO::PICTURE::floored(Wide value, Wide by) -> Wide {
  return value / by - (value % by < 0 ? 1 : 0);
}

auto PHOTO::PICTURE::across(Size size) -> Whole { return ::counted(size.w); }

auto PHOTO::PICTURE::tiles(Size size) -> Whole {
  return ::counted(size.w) * ::counted(size.h);
}

auto PHOTO::PICTURE::seat(Size size, Cell cell) -> Whole {
  if (cell.x < 0 || cell.y < 0) return NONE;
  const Whole x = Whole(cell.x), y = Whole(cell.y);
  if (x >= size.w || y >= size.h) return NONE;
  return y / SIDE * across(size) + x / SIDE;
}

auto PHOTO::PICTURE::corner(Size size, Whole tile) -> Cell {
  const Whole row = std::max<Whole>(across(size), 1);
  return {Wide(tile % row) * ::STEP, Wide(tile / row) * ::STEP};
}

auto PHOTO::PICTURE::met(Size size, const Window &window) -> Vector<Whole> {
  const Wide west = ::held(window.from.x, size.w) / ::STEP;
  const Wide east = ::held(window.to.x, size.w);
  const Wide north = ::held(window.from.y, size.h) / ::STEP;
  const Wide south = ::held(window.to.y, size.h);
  Vector<Whole> reached;
  if (
    window.from.x >= std::min(window.to.x, Wide(size.w)) ||
    window.from.y >= std::min(window.to.y, Wide(size.h)))
    return reached;
  for (Wide y = north; y * ::STEP < south; ++y)
    for (Wide x = west; x * ::STEP < east; ++x)
      reached.push_back(Whole(y) * across(size) + Whole(x));
  return reached;
}

auto PHOTO::PICTURE::window(Size size) -> Window {
  return {{0, 0}, {Wide(size.w), Wide(size.h)}};
}

auto PHOTO::PICTURE::inside(Size size, Whole tile) -> Rows {
  Rows rows{};
  const Cell at = corner(size, tile);
  const Wide wide = Wide(size.w) - at.x, deep = Wide(size.h) - at.y;
  if (wide <= 0) return rows;
  const Row row = wide >= ::STEP ? ~Row{0} : (Row{1} << wide) - 1;
  for (Wide y = 0; y < std::min(deep, ::STEP); ++y) rows[Whole(y)] = row;
  return rows;
}
