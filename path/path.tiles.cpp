// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "path.cover.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;
using PICTURE::SIDE;

struct Span {
  Whole west = 0, north = 0, across = 0, down = 0;
};

auto span(const PICTURE::Window &box, PICTURE::Size size) -> Span {
  const auto held = [](Integer at, Whole most) {
    return Whole(std::clamp(at, Integer{0}, Integer(most)));
  };
  const Whole west = held(box.from.x, size.w) / SIDE;
  const Whole north = held(box.from.y, size.h) / SIDE;
  const Whole east = (held(box.to.x, size.w) + SIDE - 1) / SIDE;
  const Whole south = (held(box.to.y, size.h) + SIDE - 1) / SIDE;
  return {west, north, east - west, south - north};
}

auto shade(const Float *rows, Whole wide, Whole across, Whole down)
  -> PICTURE::Shade {
  PICTURE::Cells cells{};
  for (Whole y = 0; y < down; ++y) {
    const Float *from = rows + y * wide;
    PICTURE::Channel *to = &cells[y * SIDE];
    for (Whole x = 0; x < across; ++x)
      to[x] = PICTURE::Channel(from[x] * 255.0f + 0.5f);
  }
  return PICTURE::shade(cells);
}

void band(
  const Edges &edges, Winding winding, PICTURE::Size size, Flag smooth,
  const Span &span, Whole row, PICTURE::Dab *dabs) {
  const Whole west = span.west * SIDE, north = (span.north + row) * SIDE;
  const Whole wide = std::min(span.across * SIDE, size.w - west);
  const Whole high = std::min(SIDE, size.h - north);
  const PICTURE::Cell from{Integer(west), Integer(north)};
  Vector<Float> rows;
  cover(
    edges, winding, {from, {from.x + Integer(wide), from.y + Integer(high)}},
    smooth, rows);
  for (Whole one = 0; one < span.across; ++one)
    dabs[one] = {
      (span.north + row) * PICTURE::across(size) + span.west + one,
      ::shade(
        &rows[one * SIDE], wide, std::min(SIDE, wide - one * SIDE), high)};
}

}  // namespace

auto PHOTO::PATH::cover(
  const Flat &flat, Winding winding, PICTURE::Size size, Flag smooth,
  const Hands &hands) -> PICTURE::Cover {
  const PICTURE::Cover none{size};
  const Span span = ::span(box(flat), size);
  if (span.across == 0 || span.down == 0) return none;
  const Edges edges = PATH::edges(flat);
  Vector<PICTURE::Dab> dabs(span.across * span.down);
  const WORK::Part part = [&](Whole row) {
    ::band(edges, winding, size, smooth, span, row, &dabs[row * span.across]);
    return true;
  };
  if (hands && !hands(span.down, part)) return none;
  for (Whole row = 0; !hands && row < span.down; ++row)
    static_cast<void>(part(row));
  return PICTURE::with(none, dabs);
}
