// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "raised.internal.hpp"
#include "raised.menu.hpp"

auto PHOTO::VIEWS::RAISED::leave(Level level, Leaving how) -> Flag {
  const Window *stands = window(level);
  Standing &now = state(level);
  if (stands == nullptr || now.leaves) return true;
  if (stands->leaving != nullptr) {
    now.leaves = true;
    const Flag goes = stands->leaving(how);
    now.leaves = false;
    if (!goes) return false;
  }
  GUI::edit(page(level), "");
  if (std::string_view(MENU::GET::raiser().page) == now.name) MENU::lower();
  now.name = "";
  return true;
}

auto PHOTO::VIEWS::RAISED::leave(Leaving how) -> Flag {
  return leave(top(), how);
}

void PHOTO::VIEWS::RAISED::lower() { static_cast<void>(leave(CALLED)); }

void PHOTO::VIEWS::RAISED::lower(STRING::Hot name) {
  if (std::string_view(name) == state(OVER).name) return lower();
  if (std::string_view(name) != state(UNDER).name) return;
  if (leave(OVER, CALLED)) static_cast<void>(leave(UNDER, CALLED));
}
