// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.hpp"

#include <metrics.hpp>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "panel";
constexpr STRING::Hot HEARD = "photo.panel.heard";
constexpr STRING::Hot SETTLED = "photo.panel.settled";
constexpr Whole LAST = 800;

void heard() {
  const METRICS::Scope span(::HEARD);
  const GUI::Handle page = FACE::GET::page(PANEL::PAGE);
  PANEL::hold(page);
}

void settled() {
  const METRICS::Scope span(::SETTLED);
  const GUI::Handle page = FACE::GET::page(PANEL::PAGE);
  PANEL::settle(page);
  PANEL::loosen(page);
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::heard}) &&
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::LAST, .turn = ::settled}) &&
  FACE::offer(
    FACE::Page{
      .name = PANEL::PAGE,
      .layout = PANEL::PAGE,
      .rank = FACE::TOOLS,
      .panel = PANEL::PLATE});

}  // namespace

auto PHOTO::VIEWS::PANEL::anew(GUI::Handle page, Born &born) -> Flag {
  const Born now = {page, GUI::GET::generation(page)};
  if (now.page == born.page && now.generation == born.generation) return false;
  born = now;
  return true;
}
