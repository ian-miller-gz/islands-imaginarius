// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.hpp"
#include "commands.hpp"
#include "commands.type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "typing", TERM = "signs";
constexpr STRING::Hot TOLD = "Prints the text that stands and its caret";
constexpr STRING::Hot SIGNS = "typing signs <text, as if it were typed>";

void told(SHELL::Session &session) { session.print(TYPING::GET::said()); }

void struck(SHELL::Session &session) {
  const String text = COMMANDS::joined(session.arguments, 2);
  if (text.empty()) return COMMANDS::refused(session, ::SIGNS);
  if (TYPING::GET::document() == 0)
    return COMMANDS::refused(session, "no text stands");
  for (Whole at = 0; at < text.size();)
    static_cast<void>(
      TYPING::hear({INPUT::KEYS::TEXT, UNICODE::decode(text, at)}));
  ::told(session);
}

const Flag filed = COMMANDS::offer({::NAME, "", ::TOLD, ::told}) &&
                   COMMANDS::offer({::NAME, ::TERM, ::SIGNS, ::struck});

}  // namespace
