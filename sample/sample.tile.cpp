// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "sample.scene.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::SAMPLE;

constexpr Float FULL = 255.0f;

auto whole(Float value) -> Channel {
  return Channel(std::clamp(value, 0.0f, ::FULL) + 0.5f);
}

template <typename Each>
void through(Size size, Whole tile, const Each &each) {
  const Cell from = corner(size, tile);
  const Integer w = std::min<Integer>(SIDE, Integer(size.w) - from.x);
  const Integer h = std::min<Integer>(SIDE, Integer(size.h) - from.y);
  for (Integer y = 0; y < h; ++y)
    for (Integer x = 0; x < w; ++x)
      each(Whole(y) * SIDE + Whole(x), Cell{from.x + x, from.y + y});
}

}  // namespace

auto PHOTO::SAMPLE::rounded(const Light &light) -> Colour {
  const Channel alpha = ::whole(light.alpha * ::FULL);
  if (alpha == 0) return {};
  return {::whole(light.red), ::whole(light.green), ::whole(light.blue), alpha};
}

auto PHOTO::SAMPLE::painted(const Scene &scene, Paint paint, Whole tile)
  -> Tile {
  Pixels pixels{};
  ::through(scene.size, tile, [&](Whole at, Cell cell) {
    pixels[at] = rounded(paint(scene, placed(scene, cell)));
  });
  return PICTURE::tile(pixels);
}

auto PHOTO::SAMPLE::shaded(const Scene &scene, Whole tile) -> Shade {
  Cells cells{};
  ::through(scene.size, tile, [&](Whole at, Cell cell) {
    cells[at] = ::whole(edged(scene, placed(scene, cell)) * ::FULL);
  });
  return PICTURE::shade(cells);
}
