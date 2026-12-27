// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <cstring>

#include "composite.sum.hpp"
#include "composite.thumb.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr double AROUND = 1.1;
constexpr double SMALL = 0.5;
constexpr double GAIN = 4;
constexpr double DUST = 1e-6;
constexpr Whole ALPHA = 3;

auto length(Whole whole, double share) -> Whole {
  return Whole(std::ceil(double(whole) * share - ::DUST));
}

auto between(double middle, Whole length, Whole most) -> Integer {
  const double from = middle - double(length) / 2;
  return Integer(std::clamp(from, 0.0, double(most - length)));
}

auto peak(const Tiles &tiles, const Window &window) -> Channel {
  Channel most = 0;
  for (const Whole tile : met(tiles.size, window))
    if (const Tile &one = at(tiles, tile))
      for (const Colour &pixel : *one) most = std::max(most, pixel.alpha);
  return most;
}

void strengthened(Vector<Byte> &cell, Channel peak) {
  Channel most = 1;
  for (Whole at = ::ALPHA; at < cell.size(); at += sizeof(Colour))
    most = std::max(most, Channel(cell[at]));
  const double gain = std::clamp(double(peak) / double(most), 1.0, ::GAIN);
  for (Whole at = ::ALPHA; at < cell.size(); at += sizeof(Colour))
    cell[at] = Byte(std::lround(double(Channel(cell[at])) * gain));
}

}  // namespace

auto PHOTO::COMPOSITE::THUMB::seen(Size size, const Window &drawn, Whole side)
  -> Window {
  const Window whole = PICTURE::window(size);
  const double wide = drawn.to.x - drawn.from.x;
  const double deep = drawn.to.y - drawn.from.y;
  if (wide <= 0 || deep <= 0) return whole;
  const double least = double(side) / double(std::max(size.w, size.h));
  const double share = std::max(
    std::max(wide / double(size.w), deep / double(size.h)) * ::AROUND, least);
  if (share > ::SMALL) return whole;
  const Whole w = ::length(size.w, share);
  const Whole h = ::length(size.h, share);
  const Integer x = ::between(drawn.from.x + wide / 2, w, size.w);
  const Integer y = ::between(drawn.from.y + deep / 2, h, size.h);
  return {{x, y}, {x + Integer(w), y + Integer(h)}};
}

void PHOTO::COMPOSITE::THUMB::lay(
  const Layer &layer, const Window &seen, Size fit, Vector<Byte> &cell,
  Whole side) {
  const Size part{
    Whole(seen.to.x - seen.from.x), Whole(seen.to.y - seen.from.y)};
  for (Whole y = 0; y < fit.h; ++y)
    for (Whole x = 0; x < fit.w; ++x) {
      Window one = THUMB::covered(part, fit, {x, y, 1, 1});
      for (Cell *corner : {&one.from, &one.to})
        *corner = {corner->x + seen.from.x, corner->y + seen.from.y};
      const Colour mean = THUMB::mean(layer.tiles, one);
      std::memcpy(&cell[(y * side + x) * sizeof(Colour)], &mean, sizeof(mean));
    }
  ::strengthened(cell, ::peak(layer.tiles, seen));
}
