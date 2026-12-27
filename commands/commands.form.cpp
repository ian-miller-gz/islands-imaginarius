// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "form", RAISE = "form [<name>]";
constexpr STRING::Hot SET = "form set <field> <number>";
constexpr STRING::Hot PAGE = "form page <number>";
constexpr STRING::Hot PREVIEW = "form preview on|off";
constexpr Whole FIELD = 2, VALUE = 3;

void told(SHELL::Session &session) { session.print(FORM::HAND::said()); }

void raised(SHELL::Session &session) {
  if (session.arguments.size() < 2) return ::told(session);
  FORM::raise(session.arguments[1]);
  if (session.arguments[1] != FORM::GET::standing())
    return COMMANDS::refused(session, "no window rose");
  ::told(session);
}

void set(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (
    said.size() <= ::VALUE ||
    !FORM::HAND::give(said[::FIELD], STRING::number<Float>(said[::VALUE])))
    return COMMANDS::refused(session, ::SET);
  ::told(session);
}

void opened(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::FIELD) return COMMANDS::refused(session, ::PAGE);
  FORM::HAND::open(Whole(STRING::number<Float>(said[::FIELD])));
  ::told(session);
}

void previewed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::FIELD) return COMMANDS::refused(session, ::PREVIEW);
  FORM::HAND::preview(said[::FIELD] == "on");
  ::told(session);
}

const Flag filed =
  COMMANDS::offer({::NAME, "", ::RAISE, ::raised}) &&
  COMMANDS::offer({::NAME, "set", ::SET, ::set}) &&
  COMMANDS::offer({::NAME, "page", ::PAGE, ::opened}) &&
  COMMANDS::offer({::NAME, "preview", ::PREVIEW, ::previewed}) &&
  COMMANDS::offer({::NAME, "reset", "Goes back to the first numbers",
                   [](SHELL::Session &) { FORM::HAND::reset(); }}) &&
  COMMANDS::offer({::NAME, "apply", "Lands it as one edit",
                   [](SHELL::Session &) { FORM::HAND::apply(); }}) &&
  COMMANDS::offer({::NAME, "cancel", "Gives it up",
                   [](SHELL::Session &) { RAISED::lower(FORM::NAME); }});

}  // namespace
