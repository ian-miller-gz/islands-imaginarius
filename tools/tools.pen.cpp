// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.pen.internal.hpp"

#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;
using namespace PHOTO::TOOLS::PEN;

void hold(Hand &hand, Seat seat, Part part) {
  hand.chosen = {seat};
  hand.held = seat;
  hand.part = part;
}

auto knot(Hand &hand, Seat seat) -> Knot & {
  return hand.path.lines[seat.line].knots[seat.knot];
}

void laid(Hand &hand, Point at) {
  if (hand.line == NONE) {
    hand.line = hand.path.lines.size();
    hand.path.lines.push_back({.closed = false});
  }
  Vector<Knot> &knots = hand.path.lines[hand.line].knots;
  knots.push_back(corner(at));
  ::hold(hand, {hand.line, knots.size() - 1}, AT);
}

void resumed(Hand &hand, Seat seat) {
  Line &line = hand.path.lines[seat.line];
  if (seat.knot == 0 && line.knots.size() > 1) line = reversed(line);
  hand.line = seat.line;
  ::hold(hand, {seat.line, line.knots.size() - 1}, OUT);
}

void parted(Hand &hand, Seat seat) {
  const Whole lines = hand.path.lines.size();
  hand.path = PATH::parted(std::move(hand.path), seat);
  const Flag gone = hand.path.lines.size() < lines;
  if (gone && hand.line == seat.line) hand.line = NONE;
  if (gone && hand.line != NONE && hand.line > seat.line) --hand.line;
  hand.chosen.clear();
  hand.held.reset();
}

void bent(Hand &hand, Seat seat) {
  Knot &knot = ::knot(hand, seat);
  knot = corner(knot.at);
  ::hold(hand, seat, AT);
}

void done(Hand &hand, const Met &met, Point at) {
  const Seat seat = met.near.seat;
  switch (met.deed) {
    case CLOSED:
      hand.path.lines[hand.line].closed = true;
      hand.line = NONE;
      return ::hold(hand, seat, IN);
    case ENDED:
      ::knot(hand, seat).out = ::knot(hand, seat).at;
      ::knot(hand, seat).smooth = false;
      return ::hold(hand, seat, OUT);
    case RESUMED:
      return ::resumed(hand, seat);
    case SPLIT:
      hand.path = split(std::move(hand.path), seat, met.near.share);
      return ::hold(hand, {seat.line, seat.knot + 1}, AT);
    case PARTED:
      return ::parted(hand, seat);
    case BENT:
      return ::bent(hand, seat);
    default:
      return ::laid(hand, at);
  }
}

}  // namespace

auto PHOTO::TOOLS::PEN::pressed(
  Hand &hand, Point at, double within, Chord chord) -> Deed {
  const Met met = PEN::met(hand, at, within, chord);
  ::done(hand, met, placed(hand, at, chord));
  return met.deed;
}
