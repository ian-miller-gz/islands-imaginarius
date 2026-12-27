// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto found(const String &name) -> STRING::Hot {
  for (const BAR::Word &word : BAR::WORDS)
    if (name == word.menu) return word.menu;
  for (const MENU::Row &row : MENU::GET::filed())
    if (*row.leads != '\0' && name == row.leads) return row.leads;
  return nullptr;
}

void told(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < 2) return session.print(MENU::GET::said());
  const STRING::Hot menu = ::found(said[1]);
  if (menu == nullptr || !MENU::GET::stocked(menu))
    return COMMANDS::refused(session, "no menu " + said[1]);
  BAR::raise(menu);
  session.print(MENU::GET::said());
}

const Flag filed = COMMANDS::offer({"menu", "", "menu [<name>]", ::told});

}  // namespace
