// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "recipe.blur.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Window;
using RECIPE::BLUR::Plane;

struct Span {
  Wide from = 0, to = 0;
};

auto covered(Wide cell, Wide side, Whole room) -> Span {
  const Wide from = cell * side, last = Wide(room);
  if (from < 0) return {0, 1};
  if (from >= last) return {last - 1, last};
  return {from, from + side};
}

auto mean(const Plane &plane, const Span &wide, const Span &deep) -> Float {
  double sum = 0;
  for (Wide y = deep.from; y < deep.to; ++y) {
    const Whole row = std::min(Whole(y), plane.h - 1) * plane.w;
    for (Wide x = wide.from; x < wide.to; ++x)
      sum += double(plane.cells[row + std::min(Whole(x), plane.w - 1)]);
  }
  return Float(sum / double((wide.to - wide.from) * (deep.to - deep.from)));
}

auto mean(const Vector<Float> &cells) -> Float {
  double sum = 0;
  for (const Float one : cells) sum += double(one);
  return Float(sum / double(cells.size()));
}

auto cut(const Window &window, PICTURE::Size size, Wide side) -> Window {
  const auto [from, to] = window;
  const Wide w = Wide(size.w), h = Wide(size.h);
  return {
    {std::max<Wide>(from.x, -1), std::max<Wide>(from.y, -1)},
    {std::min(to.x, (w + side - 1) / side + 1),
     std::min(to.y, (h + side - 1) / side + 1)}};
}

struct Rim {
  RECIPE::Reader &from;
  Wide side;
  RECIPE::Field near = {};

  auto holds(Wide x, Wide y) const -> Flag {
    const PICTURE::Size size = from.place.size;
    return x < 0 || y < 0 || (x + 1) * side > Wide(size.w) ||
           (y + 1) * side > Wide(size.h);
  }

  void lay(Wide x, Wide y, RECIPE::Field &to, Whole at) {
    const PICTURE::Size size = from.place.size;
    const Span wide = ::covered(x, side, size.w);
    const Span deep = ::covered(y, side, size.h);
    RECIPE::read(from, 0, {{wide.from, deep.from}, {wide.to, deep.to}}, near);
    to.red[at] = ::mean(near.red);
    to.green[at] = ::mean(near.green);
    to.blue[at] = ::mean(near.blue);
    to.alpha[at] = ::mean(near.alpha);
  }
};

}  // namespace

auto PHOTO::RECIPE::BLUR::halved(const Plane &plane, Whole times) -> Plane {
  const Wide side = Wide{1} << times, more = side - 1;
  const Wide w = (Wide(plane.w) + more) >> times;
  const Wide h = (Wide(plane.h) + more) >> times;
  Plane made{Whole(w + 2), Whole(h + 2), {}};
  made.cells.reserve(made.w * made.h);
  for (Wide y = -1; y <= h; ++y)
    for (Wide x = -1; x <= w; ++x)
      made.cells.push_back(
        ::mean(
          plane, ::covered(x, side, plane.w), ::covered(y, side, plane.h)));
  return made;
}

void PHOTO::RECIPE::BLUR::coarse(
  Reader &from, Whole times, const Window &window, Field &to) {
  const Wide side = Wide{1} << times;
  const Window lean = ::cut(window, from.place.size, side);
  read(from, times, lean, to);
  if (times == 0) return;
  ::Rim rim{from, side};
  Whole at = 0;
  for (Wide y = lean.from.y; y < lean.to.y; ++y)
    for (Wide x = lean.from.x; x < lean.to.x; ++x, ++at)
      if (rim.holds(x, y)) rim.lay(x, y, to, at);
}
