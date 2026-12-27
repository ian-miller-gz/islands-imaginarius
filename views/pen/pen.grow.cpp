// SPDX-License-Identifier: AGPL-3.0-or-later
#include "pen.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto PHOTO::VIEWS::PEN::grows() -> Flag { return act().hand.line != NONE; }

auto PHOTO::VIEWS::PEN::waits() -> Flag {
  const Hand &hand = act().hand;
  return grows() && hand.path.lines[hand.line].knots.size() < 2;
}

auto PHOTO::VIEWS::PEN::end() -> Flag {
  if (!grows()) return false;
  const Flag alone = waits();
  TOOLS::PEN::ended(act().hand);
  if (alone && act().fresh) act() = {.document = act().document};
  return true;
}

auto PHOTO::VIEWS::PEN::remove() -> Flag {
  Act &now = act();
  if (now.document == 0 || now.pulls || now.due) return false;
  if (waits()) return end();
  if (std::string_view(hand()) == PEN) {
    if (!TOOLS::PEN::shortened(now.hand)) return false;
    if (waits() && now.fresh) return end();
    change("act.points.remove");
    return true;
  }
  if (now.hand.chosen.empty()) return false;
  now.hand.path = TOOLS::DIRECT::removed(now.hand);
  now.hand.chosen.clear();
  now.hand.line = NONE;
  change("act.points.remove");
  return true;
}

void PHOTO::VIEWS::PEN::drop() {
  if (act().shown) VECTOR::drop();
  act() = {.document = act().document};
}
