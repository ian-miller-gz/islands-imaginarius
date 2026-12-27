// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "views.wire.hpp"

namespace {
using namespace PHOTO;
using VIEWPORT::Point;

constexpr Float RIM = 3.0f, LINE = 1.0f;
constexpr Float KNOB = 9.0f, INNER = 7.0f;

auto point(const PATH::Point &at) -> Point {
  return {Float(at.x), Float(at.y)};
}

auto thinned(const PATH::Loop &loop, Float scale) -> Vector<Point> {
  Vector<Point> kept;
  for (const PATH::Point &one : loop.points) {
    const Point at = ::point(one);
    const Flag near =
      !kept.empty() &&
      std::hypot(at.x - kept.back().x, at.y - kept.back().y) * scale < 1.0f;
    if (!near || &one == &loop.points.back()) kept.push_back(at);
  }
  if (loop.closed && kept.size() > 1) kept.push_back(kept.front());
  return kept;
}

}  // namespace

void PHOTO::VIEWS::WIRE::line(
  Vector<Piece> &pieces, const PATH::Flat &flat, Float scale) {
  Vector<Vector<Point>> loops;
  for (const PATH::Loop &loop : flat) loops.push_back(::thinned(loop, scale));
  const auto add = [&](Float wide, Ink ink) {
    for (const Vector<Point> &points : loops)
      for (Whole at = 1; at < points.size(); ++at)
        pieces.push_back({points[at - 1], points[at], wide, ink});
  };
  add(::RIM, DARK);
  add(::LINE, LIGHT);
}

void PHOTO::VIEWS::WIRE::handle(
  Vector<Piece> &pieces, VIEWPORT::Point at, Flag chosen) {
  pieces.push_back({at, at, ::KNOB, DARK});
  pieces.push_back({at, at, ::INNER, chosen ? ACCENT : LIGHT});
}
