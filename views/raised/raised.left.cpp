// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.hearing.struck.hpp"
#include "raised.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto left() -> INPUT::KEYS::Event {
  const RAISED::Window *stands = RAISED::window();
  if (stands == nullptr || *stands->act == '\0') return {};
  const auto event = GUI::GET::passed(RAISED::GET::page());
  const auto chord = KEYS::read({.event = event});
  if (!event.control || !chord) return {};
  const HEARING::Act act = HEARING::GET::act(KEYS::folded(*chord));
  return RAISED::summons(act.row.act) ? event : INPUT::KEYS::Event{};
}

const Flag filed = (HEARING::left(::left), true);

}  // namespace
