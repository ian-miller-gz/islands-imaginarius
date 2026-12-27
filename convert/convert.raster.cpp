// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.raster.hpp"

#include <algorithm>

using namespace PHOTO;
using PICTURE::SIDE;

auto PHOTO::CONVERT::blank(PICTURE::Size size) -> Raster {
  return {size.w, size.h, Vector<PICTURE::Colour>(size.w * size.h)};
}

auto PHOTO::CONVERT::held(const Rows &rows, Whole h) -> Rows {
  const Whole from = std::min(rows.from, h);
  return {from, std::min(rows.count, h - from)};
}

auto PHOTO::CONVERT::bands(Whole h, Whole parts) -> Vector<Rows> {
  const Whole count = std::min(h, parts);
  Vector<Rows> bands;
  for (Whole at = 0; at < count; ++at) {
    const Whole from = at * h / count;
    bands.push_back({from, (at + 1) * h / count - from});
  }
  return bands;
}

void PHOTO::CONVERT::put(
  Raster &raster, Whole place, const PICTURE::Tile &tile) {
  if (!tile) return;
  const PICTURE::Cell corner = PICTURE::corner({raster.w, raster.h}, place);
  const Whole west = Whole(corner.x), north = Whole(corner.y);
  const Whole wide = std::min(SIDE, raster.w - west);
  for (Whole row = 0; row < std::min(SIDE, raster.h - north); ++row)
    std::copy_n(
      tile->data() + row * SIDE, wide,
      raster.pixels.data() + (north + row) * raster.w + west);
}

auto PHOTO::CONVERT::flat(const PICTURE::Tiles &tiles) -> Raster {
  Raster raster = blank(tiles.size);
  for (Whole place = 0; place < PICTURE::tiles(tiles.size); ++place)
    put(raster, place, PICTURE::at(tiles, place));
  return raster;
}
