// SPDX-License-Identifier: AGPL-3.0-or-later
#include "handles.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Spot;
using TOOLS::HANDLES::Corners;

constexpr Whole THIRDS = 3, GRID = 8;
constexpr Float RING = 11.0f, RIM = 9.0f, HOLE = 5.0f, HEART = 3.0f;

auto point(Spot at) -> VIEWPORT::Point { return {Float(at.x), Float(at.y)}; }

auto between(Spot one, Spot other, double part) -> Spot {
  return {one.x + (other.x - one.x) * part, one.y + (other.y - one.y) * part};
}

void drawn(PATH::Flat &flat, Spot from, Spot to) {
  flat.push_back({{{from.x, from.y}, {to.x, to.y}}, false});
}

void divided(Vector<WIRE::Piece> &pieces, const Corners &corners, Whole parts) {
  const auto &[one, two, three, four] = corners;
  for (Whole at = 1; at < parts; ++at) {
    const double part = double(at) / double(parts);
    const auto add = [&](Spot from, Spot to) {
      pieces.push_back({::point(from), ::point(to), 1.0f, WIRE::LIGHT});
    };
    add(::between(one, two, part), ::between(four, three, part));
    add(::between(one, four, part), ::between(two, three, part));
  }
}

void centred(Vector<WIRE::Piece> &pieces, Spot middle) {
  const VIEWPORT::Point at = ::point(middle);
  pieces.push_back({at, at, ::RING, WIRE::DARK});
  pieces.push_back({at, at, ::RIM, WIRE::LIGHT});
  pieces.push_back({at, at, ::HOLE, WIRE::DARK});
  pieces.push_back({at, at, ::HEART, WIRE::LIGHT});
}

void knobbed(Vector<WIRE::Piece> &pieces, const Corners &corners) {
  for (Whole one = 0; one < corners.size(); ++one) {
    const Spot &from = corners[one], &to = corners[(one + 1) % corners.size()];
    WIRE::handle(pieces, ::point(from), false);
    WIRE::handle(pieces, ::point(::between(from, to, 0.5)), false);
  }
}

}  // namespace

auto PHOTO::VIEWS::HANDLES::pieces(const Shown &shown) -> Vector<WIRE::Piece> {
  Vector<WIRE::Piece> pieces;
  const auto &[corners, middle] = shown.box;
  if (shown.lines != PLAIN)
    ::divided(pieces, corners, shown.lines == THIRDS ? ::THIRDS : ::GRID);
  PATH::Flat flat;
  if (shown.framed)
    for (Whole one = 0; one < corners.size(); ++one)
      ::drawn(flat, corners[one], corners[(one + 1) % corners.size()]);
  if (shown.ruled) ::drawn(flat, shown.from, shown.to);
  WIRE::line(pieces, flat, 0.0f);
  if (shown.knobs) ::knobbed(pieces, corners);
  if (shown.middle) ::centred(pieces, middle);
  return pieces;
}
