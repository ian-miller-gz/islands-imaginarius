// SPDX-License-Identifier: AGPL-3.0-or-later
#include "settings.hpp"

#include <algorithm>
#include <utility>

#include "../../cartridge.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr auto summons(Char sign) -> KEYS::Row {
  return {
    .area = "Program",
    .act = "Settings",
    .chord = {.code = Whole(sign), .control = true}};
}
constexpr KEYS::Row SUMMONS[] = {::summons('K'), ::summons(',')};

Whole shown = NONE;

auto summoned() -> Flag {
  RAISED::raise(SETTINGS::NAME, SETTINGS::DOOR);
  return true;
}

auto heard(const KEYS::Chord &struck, Flag repeated) -> HEARING::Answer {
  for (const SETTINGS::Page &one : SETTINGS::GET::pages())
    if (one.hear != nullptr && one.hear(struck, repeated))
      return HEARING::TAKEN;
  const auto meets = [&](const KEYS::Row &row) {
    return KEYS::met(row, struck);
  };
  if (std::ranges::none_of(::SUMMONS, meets)) return HEARING::PASSED;
  if (!repeated) static_cast<void>(::summoned());
  return HEARING::TAKEN;
}

void turned();

void opened() {
  ::shown = NONE;
  ::turned();
}

auto window(STRING::Hot first) -> RAISED::Window {
  return {
    .name = SETTINGS::NAME,
    .panel = "settings.ask",
    .title = "settings.title",
    .first = first,
    .seat = RAISED::CANVAS,
    .hear = ::heard,
    .opened = ::opened,
    .turn = ::turned};
}

void turned() {
  const GUI::Handle page = RAISED::GET::page();
  SETTINGS::press(page);
  SETTINGS::show(page);
  SETTINGS::reset(page);
  const SETTINGS::Page &front = SETTINGS::GET::page();
  if (std::exchange(::shown, front.rank) != front.rank) {
    RAISED::offer(::window(front.first));
    if (front.stood != nullptr) front.stood(page);
  }
  if (front.turn != nullptr) front.turn(page);
}

const Flag filed = RAISED::offer(::window("")) &&
                   HEARING::offer(HEARING::Act{::SUMMONS[0], ::summoned}) &&
                   HEARING::offer(HEARING::Act{::SUMMONS[1], ::summoned});

}  // namespace
