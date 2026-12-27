// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "psd.read.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using PSD::Plane;

template <typename Each>
void walked(Size size, const Window &seen, Whole tile, const Each &each) {
  const Integer side = SIDE;
  const Cell at = corner(size, tile);
  const Integer west = std::max(at.x, seen.from.x);
  const Integer east = std::min(at.x + side, seen.to.x);
  const Integer south = std::min(at.y + side, seen.to.y);
  const Integer wide = seen.to.x - seen.from.x;
  for (Integer y = std::max(at.y, seen.from.y); y < south; ++y)
    for (Integer x = west; x < east; ++x)
      each(
        Whole((y - at.y) * side + x - at.x),
        Whole((y - seen.from.y) * wide + x - seen.from.x));
}

auto made(
  Size size, const Window &seen, const std::array<Plane, 4> &planes, Whole tile)
  -> Tile {
  const auto &[red, green, blue, alpha] = planes;
  const Plane &second = green.empty() ? red : green;
  const Plane &third = blue.empty() ? red : blue;
  Pixels pixels{};
  ::walked(size, seen, tile, [&](Whole at, Whole from) {
    const Channel whole = alpha.empty() ? PALETTE::WHOLE : alpha[from];
    if (whole != 0) pixels[at] = {red[from], second[from], third[from], whole};
  });
  return PICTURE::tile(pixels);
}

}  // namespace

auto PHOTO::PSD::tiled(
  Size size, const Window &seen, const std::array<Plane, 4> &planes,
  const Share &share) -> Tiles {
  const Vector<Whole> all = met(size, seen);
  Vector<Patch> patches(all.size());
  static_cast<void>(share(all.size(), [&](Whole at) {
    patches[at] = {all[at], ::made(size, seen, planes, all[at])};
    return true;
  }));
  return with({size, nullptr}, patches);
}

auto PHOTO::PSD::shaded(
  Size size, const Window &seen, const Plane &plane, Channel rest) -> Cover {
  Vector<Dab> dabs;
  for (const Whole tile : plane.empty() ? Vector<Whole>{} : met(size, seen)) {
    Cells cells;
    cells.fill(rest);
    ::walked(
      size, seen, tile, [&](Whole at, Whole from) { cells[at] = plane[from]; });
    dabs.push_back({tile, shade(cells)});
  }
  return with(Cover{size, rest, nullptr}, dabs);
}
