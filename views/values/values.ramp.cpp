// SPDX-License-Identifier: AGPL-3.0-or-later
#include <optional>
#include <utility>

#include "values.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VALUES::Row;

constexpr STRING::Hot CLEAR = "ramp";
constexpr Float RIM = 1.0f;

struct Lent {
  String page, id;
  Flag stands = false, set = false;
  std::optional<RAMP::Ramp> ramp;
};
Lent lent;

auto placed(const Row &row) -> Whole {
  return SHEET::place(
    row.sheet, row.field, row.standing.page, row.standing.values);
}

auto mixes(STRING::Hot page) -> Flag {
  return ::lent.stands && ::lent.page == page;
}

void raised(const Row &row) {
  ::lent = {row.page, row.id, true, false, {}};
  RAMP::raise(
    {.at = {row.page, row.id},
     .ramp = RECIPE::STOPS::ramp(row.standing.values, ::placed(row)),
     .take = [](const RAMP::Ramp &ramp, Flag set) {
       ::lent.ramp = ramp;
       ::lent.set = ::lent.set || set;
     }});
}

auto taken(const Row &row) -> VALUES::Told {
  const auto given = std::exchange(::lent.ramp, {});
  const Flag set = std::exchange(::lent.set, false);
  if (given)
    RECIPE::STOPS::put(row.standing.values, ::placed(row), *given);
  if (!RAMP::GET::standing()) ::lent.stands = false;
  if (!given) return VALUES::STILL;
  return set ? VALUES::SET : VALUES::PULLED;
}

}  // namespace

auto PHOTO::VIEWS::VALUES::ramped(const Row &row) -> Told {
  const Flag ours = ::mixes(row.page) && ::lent.id == row.id;
  const Told told = ours ? ::taken(row) : STILL;
  if (pressed(row, row.id)) ::raised(row);
  GUI::set(row.document, row.id, GUI::Style{::CLEAR});
  return told;
}

void PHOTO::VIEWS::VALUES::strip(
  const Row &row, const GFX::Viewport &place, GFX::Pass &pass) {
  const Float rim = ROOM::placed({0.0f, 0.0f, ::RIM, ::RIM}).w;
  const GFX::Viewport in = {
    place.x + rim, place.y + rim, place.w - 2.0f * rim, place.h - 2.0f * rim};
  const GFX::Viewport seen = GET::seen(in);
  if (seen.w < 1.0f || seen.h < 1.0f) return;
  RAMP::lay(
    String(row.page) + "." + row.id,
    RECIPE::STOPS::ramp(row.standing.values, ::placed(row)), in, pass, seen);
}

auto PHOTO::VIEWS::VALUES::ramping(STRING::Hot page) -> Flag {
  return ::mixes(page) && RAMP::GET::pulling();
}
