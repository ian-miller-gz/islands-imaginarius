// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.carry.hpp"

namespace {
using namespace PHOTO::TOOLS::CARRY;
using PHOTO::Wide;

auto drawn(const Slot &list, Float row, Float y) -> Wide {
  const Float top = y - list.y, foot = list.y + list.h - y;
  if (top < row && top <= foot) return -1;
  return foot < row ? 1 : 0;
}

}  // namespace

auto PHOTO::TOOLS::CARRY::scrolled(
  Pace &pace, Float seconds, const Slot &list, Float row, Point at) -> Wide {
  const Wide toward = ::drawn(list, row, at.y);
  if (toward == 0) {
    pace = {};
    return 0;
  }
  pace.waited += seconds;
  const Float due = pace.going ? BEAT : REST;
  if (pace.waited < due) return 0;
  pace = {pace.waited - due, true};
  return toward;
}
