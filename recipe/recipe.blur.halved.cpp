// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "recipe.blur.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Window;
using RECIPE::BLUR::Plane;

struct Span {
  Integer from = 0, to = 0;
};

auto covered(Integer cell, Integer side, Whole room) -> Span {
  const Integer from = cell * side, last = Integer(room);
  if (from < 0) return {0, 1};
  if (from >= last) return {last - 1, last};
  return {from, from + side};
}

auto mean(const Plane &plane, const Span &wide, const Span &deep) -> Float {
  double sum = 0;
  for (Integer y = deep.from; y < deep.to; ++y) {
    const Whole row = std::min(Whole(y), plane.h - 1) * plane.w;
    for (Integer x = wide.from; x < wide.to; ++x)
      sum += double(plane.cells[row + std::min(Whole(x), plane.w - 1)]);
  }
  return Float(sum / double((wide.to - wide.from) * (deep.to - deep.from)));
}

auto mean(const Vector<Float> &cells) -> Float {
  double sum = 0;
  for (const Float one : cells) sum += double(one);
  return Float(sum / double(cells.size()));
}

auto cut(const Window &window, PICTURE::Size size, Integer side) -> Window {
  const auto [from, to] = window;
  const Integer w = Integer(size.w), h = Integer(size.h);
  return {
    {std::max<Integer>(from.x, -1), std::max<Integer>(from.y, -1)},
    {std::min(to.x, (w + side - 1) / side + 1),
     std::min(to.y, (h + side - 1) / side + 1)}};
}

struct Rim {
  RECIPE::Reader &from;
  Integer side;
  RECIPE::Field near = {};

  auto holds(Integer x, Integer y) const -> Flag {
    const PICTURE::Size size = from.place.size;
    return x < 0 || y < 0 || (x + 1) * side > Integer(size.w) ||
           (y + 1) * side > Integer(size.h);
  }

  void lay(Integer x, Integer y, RECIPE::Field &to, Whole at) {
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
  const Integer side = Integer{1} << times, more = side - 1;
  const Integer w = (Integer(plane.w) + more) >> times;
  const Integer h = (Integer(plane.h) + more) >> times;
  Plane made{Whole(w + 2), Whole(h + 2), {}};
  made.cells.reserve(made.w * made.h);
  for (Integer y = -1; y <= h; ++y)
    for (Integer x = -1; x <= w; ++x)
      made.cells.push_back(
        ::mean(
          plane, ::covered(x, side, plane.w), ::covered(y, side, plane.h)));
  return made;
}

void PHOTO::RECIPE::BLUR::coarse(
  Reader &from, Whole times, const Window &window, Field &to) {
  const Integer side = Integer{1} << times;
  const Window lean = ::cut(window, from.place.size, side);
  read(from, times, lean, to);
  if (times == 0) return;
  ::Rim rim{from, side};
  Whole at = 0;
  for (Integer y = lean.from.y; y < lean.to.y; ++y)
    for (Integer x = lean.from.x; x < lean.to.x; ++x, ++at)
      if (rim.holds(x, y)) rim.lay(x, y, to, at);
}
