// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../cartridge.hpp"
#include "../../session.hpp"
#include "../views.rulers.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace VALUES = SESSION::VALUES;
namespace VALUES_OF = PHOTO::VIEWS::VALUES;

struct Switch {
  STRING::Hot id = "", key = "";
};
constexpr Switch SWITCHES[] = {
  {"settings.wheel", "wheel"}, {"settings.outline", "outline"}};

auto sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet one = {
    SETTINGS::NAME,
    "",
    {{.id = "spacing",
      .least = 1,
      .most = Float(RULERS::WIDEST),
      .resting = Float(RULERS::RESTING),
      .bend = 3}}};
  return one;
}

void spaced() {
  static VALUES_OF::Standing standing;
  standing.values = {Float(RULERS::GET::spacing())};
  if (VALUES_OF::turn(SETTINGS::NAME, ::sheet(), standing) != VALUES_OF::STILL)
    RULERS::space(Whole(standing.values.front()));
  VALUES_OF::loosen(SETTINGS::NAME, ::sheet());
}

void turned(GUI::Handle page) {
  ::spaced();
  for (const auto &[id, key] : ::SWITCHES) {
    const VALUES::Row *row = VALUES::GET::row(key);
    if (row == nullptr) continue;
    const Flag stands = row->get(NONE) == VALUES::YES;
    const Flag on = CELLS::ticked(page, id, stands);
    if (on != stands) static_cast<void>(row->set(NONE, VALUES::affirmed(on)));
    CELLS::tick(page, id, on);
  }
}

const Flag filed = SETTINGS::offer(
  {.name = "canvas",
   .rank = SETTINGS::CANVAS,
   .first = "settings.wheel",
   .turn = ::turned});

}  // namespace
