// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "tools.pen.internal.hpp"

using namespace PHOTO;
using namespace PHOTO::TOOLS::PEN;

namespace {

constexpr double TENTH = 10;

auto fine(Point at) -> Point {
  return {
    std::round(at.x * ::TENTH) / ::TENTH, std::round(at.y * ::TENTH) / ::TENTH};
}

}  // namespace

void PHOTO::TOOLS::PEN::pulled(Hand &hand, Point to, Chord chord) {
  if (!hand.held) return;
  PATH::Knot &knot = hand.path.lines[hand.held->line].knots[hand.held->knot];
  const Point out = chord.shift ? straight(knot.at, to) : ::fine(to);
  const Point in{2 * knot.at.x - out.x, 2 * knot.at.y - out.y};
  if (hand.part != PATH::OUT && (hand.part == PATH::IN || !chord.alt))
    knot.in = in;
  if (hand.part != PATH::IN || !chord.alt) knot.out = out;
  knot.smooth = PATH::aligned(knot);
}

void PHOTO::TOOLS::PEN::ended(Hand &hand) {
  if (hand.line == NONE) return;
  const auto at = hand.path.lines.begin() + std::ptrdiff_t(hand.line);
  if (at->knots.size() < 2) hand.path.lines.erase(at);
  hand.line = NONE;
  hand.held.reset();
  hand.chosen.clear();
}

auto PHOTO::TOOLS::PEN::shortened(Hand &hand) -> Flag {
  if (hand.line == NONE) return false;
  const Whole lines = hand.path.lines.size(), line = hand.line;
  const Whole last = hand.path.lines[line].knots.size() - 1;
  hand.path = PATH::parted(std::move(hand.path), {line, last});
  hand.held.reset();
  hand.chosen.clear();
  if (hand.path.lines.size() < lines) return hand.line = NONE, true;
  hand.chosen = {{line, last - 1}};
  return true;
}

void PHOTO::TOOLS::PEN::took(Hand &hand, Path path) {
  hand.path = std::move(path);
  const Vector<PATH::Line> &lines = hand.path.lines;
  hand.held.reset();
  if (hand.line != NONE && (hand.line >= lines.size() || lines[hand.line].closed))
    hand.line = NONE;
  std::erase_if(hand.chosen, [&](const Seat &seat) {
    return seat.line >= lines.size() ||
           seat.knot >= lines[seat.line].knots.size();
  });
}
