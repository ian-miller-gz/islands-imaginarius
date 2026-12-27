// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.hpp"

#include <algorithm>
#include <string_view>

#include "raised.internal.hpp"

namespace {
using namespace PHOTO::VIEWS;
using RAISED::Level;
using RAISED::Standing;
using RAISED::Window;

auto filed() -> Vector<Window> & {
  static Vector<Window> rows;
  return rows;
}

auto placed(STRING::Hot name) -> GFX::Viewport {
  for (const Level one : {RAISED::UNDER, RAISED::OVER})
    if (std::string_view(name) == RAISED::state(one).name)
      return ROOM::placed(RAISED::state(one).hung.box);
  return {};
}

template <Level LEVEL>
void lain(GFX::Pass &pass) {
  const Window *stands = RAISED::window(LEVEL);
  if (stands == nullptr || stands->under == nullptr) return;
  const auto [x, y, w, h] = RAISED::state(LEVEL).hung.box;
  stands->under(pass, ROOM::placed({x, y + RAISED::HEAD, w, h - RAISED::HEAD}));
}

}  // namespace

auto PHOTO::VIEWS::RAISED::find(std::string_view name) -> const Window * {
  const auto at = std::ranges::find(::filed(), name, [](const Window &one) {
    return std::string_view(one.name);
  });
  return at == ::filed().end() ? nullptr : &*at;
}

auto PHOTO::VIEWS::RAISED::summons(std::string_view act) -> Flag {
  return !act.empty() &&
         std::ranges::contains(::filed(), act, [](const Window &one) {
           return std::string_view(one.act);
         });
}

auto PHOTO::VIEWS::RAISED::window(Level level) -> const Window * {
  return *state(level).name == '\0' ? nullptr : find(state(level).name);
}

auto PHOTO::VIEWS::RAISED::offer(const Window &window) -> Flag {
  for (Window &row : ::filed())
    if (std::string_view(row.name) == window.name) return row = window, true;
  ::filed().push_back(window);
  return FACE::offer(
    FACE::Page{
      .name = window.name,
      .layout = window.name,
      .rank = window.holds ? FACE::HELD : FACE::RAISED,
      .under = window.holds ? ::lain<UNDER> : ::lain<OVER>,
      .panel = window.panel,
      .seat = ::placed});
}
