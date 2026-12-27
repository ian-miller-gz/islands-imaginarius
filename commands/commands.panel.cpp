// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "panel";
constexpr STRING::Hot TOLD = "panel [<name> | press <name> | reset]";
constexpr STRING::Hot NAMES[] = {"colour",      "swatches", "properties",
                                 "adjustments", "history",  "layers",
                                 "histogram"};

void stated(SHELL::Session &session) {
  String said = ::NAME;
  for (const STRING::Hot name : ::NAMES)
    if (const auto [x, y, w, h] = DOCK::GET::room(name); h > 0.0f)
      said += std::format(" {} {:.0f},{:.0f},{:.0f},{:.0f}", name, x, y, w, h);
  session.print(said);
}

void raised(SHELL::Session &session) {
  const String &name = session.arguments[1];
  DOCK::show(name.c_str());
  if (!DOCK::GET::shown(name.c_str())) return COMMANDS::refused(session, TOLD);
  ::stated(session);
}

void pressed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < 3 || !DOCK::toggle(said[2].c_str()))
    return COMMANDS::refused(session, ::TOLD);
  ::stated(session);
}

void begun(SHELL::Session &session) {
  DOCK::reset();
  ::stated(session);
}

void told(SHELL::Session &session) {
  session.arguments.size() < 2 ? ::stated(session) : ::raised(session);
}

const Flag filed = COMMANDS::offer({::NAME, "", ::TOLD, ::told}) &&
                   COMMANDS::offer({::NAME, "press", ::TOLD, ::pressed}) &&
                   COMMANDS::offer({::NAME, "reset", ::TOLD, ::begun});

}  // namespace
