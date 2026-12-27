// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.direct.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

using namespace PHOTO;
using namespace PHOTO::TOOLS::DIRECT;

namespace {

void levelled(PATH::Knot &knot, Point PATH::Knot::*hand, Point PATH::Knot::*other) {
  const Point at = knot.at;
  const double x = at.x - (knot.*hand).x, y = at.y - (knot.*hand).y;
  const double way = std::hypot(x, y);
  const double length =
    std::hypot((knot.*other).x - at.x, (knot.*other).y - at.y);
  if (way <= 0 || length <= 0) return;
  knot.*other = {at.x + x / way * length, at.y + y / way * length};
}

void turned(PATH::Knot &knot, PATH::Part part, Point by, Flag alone) {
  const auto hand = part == PATH::IN ? &PATH::Knot::in : &PATH::Knot::out;
  const auto other = part == PATH::IN ? &PATH::Knot::out : &PATH::Knot::in;
  knot.*hand = {(knot.*hand).x + by.x, (knot.*hand).y + by.y};
  if (alone) knot.smooth = false;
  if (knot.smooth) ::levelled(knot, hand, other);
}

void choose(Hand &hand, const Vector<Seat> &seats, Flag more) {
  const auto has = [&](Seat seat) {
    return std::ranges::contains(hand.chosen, seat);
  };
  const Flag held = std::ranges::all_of(seats, has);
  if (!more && !held) hand.chosen = seats;
  if (!more) return;
  if (held)
    std::erase_if(
      hand.chosen, [&](Seat one) { return std::ranges::contains(seats, one); });
  else
    for (const Seat seat : seats)
      if (!has(seat)) hand.chosen.push_back(seat);
}

}  // namespace

auto PHOTO::TOOLS::DIRECT::pressed(
  Hand &hand, Point at, double within, Flag more) -> Flag {
  const auto [part, seat, share] =
    PATH::near(hand.path, at, within, hand.chosen);
  hand.part = part;
  hand.held.reset();
  if (part == PATH::NOTHING) return false;
  if (part == PATH::IN || part == PATH::OUT) return hand.held = seat, true;
  if (part == PATH::AT) return ::choose(hand, {seat}, more), true;
  const Whole count = hand.path.lines[seat.line].knots.size();
  ::choose(hand, {seat, {seat.line, (seat.knot + 1) % count}}, more);
  return true;
}

auto PHOTO::TOOLS::DIRECT::moved(const Hand &start, Point by, Flag alone)
  -> PATH::Path {
  PATH::Path path = start.path;
  if (start.held) {
    const auto [line, knot] = *start.held;
    ::turned(path.lines[line].knots[knot], start.part, by, alone);
    return path;
  }
  for (const auto &[line, knot] : start.chosen) {
    PATH::Knot &one = path.lines[line].knots[knot];
    for (Point *point : {&one.at, &one.in, &one.out})
      *point = {point->x + by.x, point->y + by.y};
  }
  return path;
}

auto PHOTO::TOOLS::DIRECT::removed(const Hand &hand) -> PATH::Path {
  Vector<Seat> seats = hand.chosen;
  std::ranges::sort(seats, [](Seat one, Seat other) {
    return std::pair{one.line, one.knot} > std::pair{other.line, other.knot};
  });
  PATH::Path path = hand.path;
  for (const Seat seat : seats) path = PATH::parted(std::move(path), seat);
  return path;
}
