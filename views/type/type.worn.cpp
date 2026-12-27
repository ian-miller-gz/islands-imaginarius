// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include <island/window/backend/window.hpp>

#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

void worn() {
  if (std::string_view(ROSTER::GET::hand().name) != TYPING::NAME) return;
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (hover.over) GUI::wear(SPLIT::GET::page(hover.region), WINDOW::IBEAM);
}

const Flag filed =
  VIEWS::offer(Turn{.name = "type.worn", .stage = TURN, .turn = ::worn});

}  // namespace
