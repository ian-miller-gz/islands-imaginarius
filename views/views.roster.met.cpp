// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.roster.met.hpp"

#include <algorithm>

auto PHOTO::VIEWS::ROSTER::met(const KEYS::Chord &struck, const Stroke &how)
  -> Flag {
  namespace SLOTS = PHOTO::TOOLS::SLOTS;
  constexpr Whole STRUCK = 0;
  const Vector<Tool> &tools = GET::tools();
  Vector<SLOTS::Seat> seats = GET::seats();
  for (Whole tool = 0; tool < tools.size(); ++tool)
    seats[tool].slot = KEYS::met(tools[tool].key, struck) ? STRUCK : NONE;
  const Whole hand = GET::place();
  const Whole next = how.on ? SLOTS::next(seats, hand, STRUCK)
                            : SLOTS::shown(seats, hand, STRUCK);
  if (next != NONE && !how.repeated) take(tools[next].name);
  return next != NONE;
}
