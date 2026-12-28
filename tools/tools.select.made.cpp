// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.modify.hpp"
#include "tools.select.figure.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::SELECT;

constexpr double TOLERANCE = 0.005;
constexpr Float REACH = 3.0f;
constexpr Whole PASSES = 4;

auto oval(const Box &box) -> PATH::Flat {
  const PATH::Turn turn{.e = double(box.x), .f = double(box.y)};
  return PATH::flat(
    PATH::turned(PATH::ellipse(double(box.w), double(box.h)), turn),
    ::TOLERANCE);
}

auto freehand(const Vector<PICTURE::Spot> &spots) -> PATH::Flat {
  PATH::Loop loop;
  for (const auto [x, y] : spots) loop.points.push_back({x, y});
  return {loop};
}

auto hard(const Figure &figure, PICTURE::Size size, const WORK::Share &share)
  -> PICTURE::Cover {
  if (figure.kind == RECTANGLE)
    return PICTURE::cover(rectangle(figure.box, size));
  return PATH::cover(
    figure.kind == ELLIPSE ? ::oval(figure.box) : ::freehand(figure.spots),
    PATH::NONZERO, size, figure.smooth, share);
}

}  // namespace

auto PHOTO::TOOLS::SELECT::window(const Figure &figure) -> PICTURE::Window {
  if (figure.kind == FREEHAND) return PATH::box(::freehand(figure.spots));
  const auto &[x, y, w, h] = figure.box;
  return {{x, y}, {x + Wide(w), y + Wide(h)}};
}

auto PHOTO::TOOLS::SELECT::cost(const Figure &figure, PICTURE::Size size)
  -> Whole {
  const Wide reach = Wide(figure.feather * ::REACH);
  const auto [from, to] = window(figure);
  const Wide w =
    std::min<Wide>(to.x + reach, size.w) - std::max<Wide>(from.x - reach, 0);
  const Wide h =
    std::min<Wide>(to.y + reach, size.h) - std::max<Wide>(from.y - reach, 0);
  if (w <= 0 || h <= 0) return 0;
  return Whole(w) * Whole(h) * (reach > 0 ? ::PASSES : 1);
}

auto PHOTO::TOOLS::SELECT::made(
  const Figure &figure, PICTURE::Size size, const WORK::Share &share)
  -> PICTURE::Cover {
  PICTURE::Cover cover = ::hard(figure, size, share);
  if (!(figure.feather > 0.0f)) return cover;
  return MODIFY::feathered(cover, figure.feather, share);
}
