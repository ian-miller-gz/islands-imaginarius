// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../session.hpp"
#include "views.rulers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace VALUES = SESSION::VALUES;

Flag cells = false;
Whole pace = RULERS::RESTING;

auto spaced(Whole, const String &value) -> Flag {
  const Integer read = STRING::number<Integer>(value);
  if (read < 1 || read > Integer(RULERS::WIDEST)) return false;
  RULERS::space(Whole(read));
  return true;
}

const Flag filed =
  VALUES::offer(
    VALUES::flagged<RULERS::GET::grid, [](Flag on) { ::cells = on; }>(
      "grid", false)) &&
  VALUES::offer(
    {.key = "spacing",
     .first = std::to_string(RULERS::RESTING),
     .whose = VALUES::SETTING,
     .get = [](Whole) { return std::to_string(::pace); },
     .set = ::spaced});

}  // namespace

void PHOTO::VIEWS::RULERS::grid(Flag on) {
  ::cells = on;
  if (on) extras(true);
}

void PHOTO::VIEWS::RULERS::space(Whole pixels) {
  ::pace = std::clamp(pixels, Whole{1}, WIDEST);
}

auto PHOTO::VIEWS::RULERS::GET::grid() -> Flag { return ::cells; }

auto PHOTO::VIEWS::RULERS::GET::spacing() -> Whole { return ::pace; }
