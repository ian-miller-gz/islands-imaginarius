// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.pen.internal.hpp"

#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;
using namespace PHOTO::TOOLS::PEN;

auto away(Point one, Point other) -> double {
  return std::hypot(one.x - other.x, one.y - other.y);
}

auto grown(const Hand &hand, Point at, double within) -> Met {
  if (hand.line == NONE) return {};
  const Vector<Knot> &knots = hand.path.lines[hand.line].knots;
  if (knots.empty()) return {};
  const Seat first{hand.line, 0}, last{hand.line, knots.size() - 1};
  if (knots.size() > 1 && ::away(at, knots.front().at) <= within)
    return {CLOSED, {AT, first}};
  if (::away(at, knots.back().at) <= within) return {ENDED, {AT, last}};
  return {};
}

}  // namespace

auto PHOTO::TOOLS::PEN::met(const Hand &hand, Point at, double within, Chord chord) -> Met {
  const Met own = ::grown(hand, at, within);
  if (own.deed != TOOLS::PEN::NOTHING) return own;
  const Near near = PATH::near(hand.path, at, within);
  if (near.part == ALONG) return {SPLIT, near};
  if (near.part != AT) return {hand.line == NONE ? BEGUN : ADDED, {}};
  if (chord.alt) return {BENT, near};
  const Line &line = hand.path.lines[near.seat.line];
  const Flag end =
    near.seat.knot == 0 || near.seat.knot + 1 == line.knots.size();
  const Flag resumes = !line.closed && end && hand.line == NONE;
  return {resumes ? RESUMED : PARTED, near};
}

auto PHOTO::TOOLS::PEN::deed(
  const Hand &hand, Point at, double within, Chord chord) -> Deed {
  return met(hand, at, within, chord).deed;
}

auto PHOTO::TOOLS::PEN::placed(const Hand &hand, Point at, Chord chord)
  -> Point {
  if (chord.shift && hand.line != NONE)
    return straight(hand.path.lines[hand.line].knots.back().at, at);
  return {std::round(at.x), std::round(at.y)};
}

auto PHOTO::TOOLS::PEN::straight(Point from, Point to) -> Point {
  const auto [x, y, w, h] = FIGURE::lined(from, to, {.even = true}, 0);
  return {x + w, y + h};
}
