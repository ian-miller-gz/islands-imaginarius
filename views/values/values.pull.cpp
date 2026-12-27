// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "values.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Float SLACK = 4.0f;
constexpr Float SPAN = 300.0f;

}  // namespace

auto PHOTO::VIEWS::VALUES::pull() -> Pull & {
  static Pull now;
  return now;
}

auto PHOTO::VIEWS::VALUES::pulled(const Row &row, Float now)
  -> std::optional<Float> {
  Pull &held = pull();
  const Float at = GUI::GET::spot(row.document).x;
  for (const GUI::Event &event : GUI::GET::events(row.document))
    if (event.kind == GUI::Event::PRESSED && event.id == row.id)
      held = {row.page, row.id, true, false, at, now};
  if (!held.stands || held.id != row.id || held.page != row.page) return {};
  held.stands = GUI::GET::held(row.document);
  if (!held.stands) return {};
  const Float across = at - held.from;
  held.pulled = held.pulled || std::abs(across) >= ::SLACK;
  if (!held.pulled) return {};
  const SHEET::Field &own = field(row);
  return SHEET::valued(own, SHEET::along(own, held.value) + across / ::SPAN);
}
