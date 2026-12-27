// SPDX-License-Identifier: AGPL-3.0-or-later
#include <optional>

#include "canvas.menus.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace MENUS = PHOTO::VIEWS::CANVAS::MENUS;

constexpr STRING::Hot NAME = "canvas.menu", SPOT = "canvas.spot";
constexpr STRING::Hot PAGES[] = {"upper", "lower"};
constexpr Whole SEATED = 957;

struct Asked {
  PRESS::Pull pull;
  GUI::Position at;
  Whole frames = 0;
};
std::optional<Asked> asked;

auto wanted(const PRESS::Pull &pull) -> Flag {
  if (*MENUS::wanted() == '\0' || *RAISED::GET::standing() != '\0')
    return false;
  const Float scale = VIEWPORTS::GET::standing(pull.region).scale;
  const VIEWPORT::Point from = VIEWPORTS::GET::window(pull.region).from;
  const ROOM::Box at = ROOM::boxed(
    {(pull.from.x - from.x) * scale, (pull.from.y - from.y) * scale, 0, 0});
  ::asked = {pull, {at.x, at.y}};
  return true;
}

void turned() {
  MENUS::turn();
  if (!::asked) return;
  auto &[pull, at, frames] = *::asked;
  const GUI::Handle page = SPLIT::GET::page(pull.region);
  GUI::set(page, ::SPOT, at);
  GUI::set(page, ::SPOT, GUI::Visibility{frames < 2});
  if (frames++ == 1) MENUS::raise(pull, {::PAGES[pull.region], ::SPOT});
  if (frames > 2) ::asked.reset();
}

const Flag filed =
  PRESS::offer({.name = ::NAME, .asked = ::wanted}) &&
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::SEATED, .turn = ::turned});

}  // namespace
