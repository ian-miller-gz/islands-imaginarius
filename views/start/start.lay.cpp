// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "start.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using ROOM::Box;
using SESSION::RECENT::Fact;

constexpr STRING::Hot CALL = "start.open", SAMPLE = "start.sample";
constexpr Float PAD = 16.0f, BUTTON = 28.0f, PITCH = 36.0f, LINE = 16.0f;
constexpr Float TITLE = 10.0f;
constexpr Float WEST = 8.0f;

struct Button {
  STRING::Hot id = "";
  Float x = 0, w = 0;
};
constexpr Button BUTTONS[] = {
  {::CALL, 16, 120}, {"start.new", 144, 112}, {::SAMPLE, 264, 120}};

void buttons(GUI::Handle page, const START::Plan &plan) {
  Float y = ::PAD;
  for (const auto &[id, x, w] : ::BUTTONS) {
    const Float wide = plan.sheet.w - 2 * ::PAD;
    START::seat(
      page, id,
      plan.broad ? Box{x, ::PAD, w, ::BUTTON} : Box{::PAD, y, wide, ::BUTTON});
    y += ::PITCH;
  }
  const Flag idle = START::GET::making();
  GUI::set(page, ::SAMPLE, GUI::Style{idle ? "paper.idle" : "paper"});
}

}  // namespace

void PHOTO::VIEWS::START::seat(
  GUI::Handle page, const String &id, const Box &box) {
  const STRING::Hot name = id.c_str();
  GUI::set(page, name, GUI::Visibility{box.w > 0.0f});
  if (box.w <= 0.0f) return;
  GUI::set(page, name, GUI::Position{box.x, box.y});
  GUI::set(page, name, GUI::Extent{box.w, box.h});
}

void PHOTO::VIEWS::START::lay(GUI::Handle page, const Plan &plan) {
  const Vector<Fact> all = files();
  const Float wide = plan.sheet.w - 2 * ::PAD;
  const Float broad = wide + 2 * ::WEST;
  const Flag listed = plan.rows > 0;
  ::buttons(page, plan);
  seat(page, "start.line", {::PAD, plan.line, listed ? wide : 0.0f, 1});
  seat(
    page, "start.recent",
    {::PAD, plan.line + ::TITLE, listed ? wide : 0.0f, ::LINE});
  seat(page, "start.drop", {::PAD, plan.drop, wide, ::LINE});
  for (Whole place = 0; place < ROWS; ++place) {
    const String row = std::format("start.{}", place);
    const Flag stands = place < plan.rows;
    const Float y = plan.first + Float(place) * DEEP;
    seat(page, row, {::PAD - ::WEST, y, stands ? broad : 0.0f, DEEP});
    if (stands) write(page, row, all[place], broad, plan.broad);
  }
}
