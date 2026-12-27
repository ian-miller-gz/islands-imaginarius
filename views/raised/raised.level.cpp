// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <string_view>

#include "raised.internal.hpp"

namespace {
using namespace PHOTO::VIEWS;
}  // namespace

auto PHOTO::VIEWS::RAISED::state(Level level) -> Standing & {
  static std::array<Standing, LEVELS> now;
  return now[level];
}

auto PHOTO::VIEWS::RAISED::top() -> Level {
  const Flag bare = *state(OVER).name == '\0';
  return bare && *state(UNDER).name != '\0' ? UNDER : OVER;
}

auto PHOTO::VIEWS::RAISED::window() -> const Window * { return window(top()); }

auto PHOTO::VIEWS::RAISED::page(Level level) -> GUI::Handle {
  return window(level) == nullptr ? GUI::NONE
                                  : FACE::GET::page(state(level).name);
}

auto PHOTO::VIEWS::RAISED::GET::standing() -> STRING::Hot {
  return state(top()).name;
}

auto PHOTO::VIEWS::RAISED::GET::stands(std::string_view name) -> Flag {
  return !name.empty() &&
         (name == state(UNDER).name || name == state(OVER).name);
}

auto PHOTO::VIEWS::RAISED::GET::at() -> const Control & {
  static const Control NOWHERE;
  return window() == nullptr ? NOWHERE : state(top()).hung.at.control;
}

auto PHOTO::VIEWS::RAISED::GET::page() -> GUI::Handle {
  return RAISED::page(top());
}

auto PHOTO::VIEWS::RAISED::GET::inside() -> GFX::Viewport {
  if (window() == nullptr) return {};
  const auto [x, y, w, h] = state(top()).hung.box;
  return ROOM::placed({x, y + HEAD, w, h - HEAD});
}
