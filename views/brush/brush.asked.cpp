// SPDX-License-Identifier: AGPL-3.0-or-later
#include <optional>
#include <string_view>

#include "brush.window.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot SPOT = "canvas.spot", AREA = "Paint";
constexpr STRING::Hot PAGES[] = {"upper", "lower"};
constexpr Whole F5 = 5, SEATED = 956;

struct Asked {
  Whole region = 0;
  GUI::Position at;
  Whole frames = 0;
};
std::optional<Asked> asked;

auto stands() -> Flag {
  return std::string_view(RAISED::GET::standing()) == BRUSH::WINDOW;
}

auto wanted(const PRESS::Pull &pull) -> Flag {
  if (!ROSTER::GET::hand().tipped) return false;
  if (::stands()) RAISED::lower();
  const Float scale = VIEWPORTS::GET::standing(pull.region).scale;
  const VIEWPORT::Point from = VIEWPORTS::GET::window(pull.region).from;
  const ROOM::Box at = ROOM::boxed(
    {(pull.from.x - from.x) * scale, (pull.from.y - from.y) * scale, 0, 0});
  const ROOM::Box nought = ROOM::boxed({0, 0, 0, 0});
  ::asked = {pull.region, {at.x - nought.x, at.y - nought.y}};
  return true;
}

void turned() {
  if (!::asked) return;
  auto &[region, at, frames] = *::asked;
  const GUI::Handle page = SPLIT::GET::page(region);
  GUI::set(page, ::SPOT, at);
  GUI::set(page, ::SPOT, GUI::Visibility{frames < 2});
  if (frames++ == 1) BRUSH::raise({::PAGES[region], ::SPOT});
  if (frames > 2) ::asked.reset();
}

auto keyed() -> Flag {
  if (!ROSTER::GET::hand().tipped) return false;
  BRUSH::raise({OPTIONS::NAME, OPTIONS::TIP});
  return true;
}

const Flag filed = [] {
  OPTIONS::tipped(BRUSH::raise);
  return PRESS::offer({.name = "tip", .asked = ::wanted}) &&
         VIEWS::offer(
           Turn{
             .name = "brush.asked",
             .stage = TURN,
             .rank = ::SEATED,
             .turn = ::turned}) &&
         HEARING::offer(
           HEARING::Act{
             {.area = ::AREA,
              .act = "Brush tip",
              .chord = {.action = INPUT::KEYS::HOTKEY, .code = ::F5}},
             ::keyed});
}();

}  // namespace
