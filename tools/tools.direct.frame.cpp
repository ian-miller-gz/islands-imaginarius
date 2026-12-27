// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.direct.hpp"

using namespace PHOTO;

void PHOTO::TOOLS::DIRECT::framed(Hand &hand, Point from, Point to, Flag more) {
  if (!more) hand.chosen.clear();
  const auto [west, east] = std::minmax(from.x, to.x);
  const auto [north, south] = std::minmax(from.y, to.y);
  for (Whole line = 0; line < hand.path.lines.size(); ++line)
    for (Whole knot = 0; knot < hand.path.lines[line].knots.size(); ++knot) {
      const auto [x, y] = hand.path.lines[line].knots[knot].at;
      const Flag within = x >= west && x <= east && y >= north && y <= south;
      if (within && !std::ranges::contains(hand.chosen, Seat{line, knot}))
        hand.chosen.push_back({line, knot});
    }
}

void PHOTO::TOOLS::DIRECT::all(Hand &hand) {
  hand.chosen.clear();
  for (Whole line = 0; line < hand.path.lines.size(); ++line)
    for (Whole knot = 0; knot < hand.path.lines[line].knots.size(); ++knot)
      hand.chosen.push_back({line, knot});
}
