// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole SHOWN = 5;
constexpr STRING::Hot TOLD = "find [<text>]";

void told(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  String sought;
  for (Whole word = 1; word < said.size(); ++word)
    sought += (word > 1 ? " " : "") + said[word];
  if (!sought.empty()) return session.print(FIND::GET::said(sought, ::SHOWN));
  const Flag open = String(RAISED::GET::standing()) == FIND::NAME;
  String line = std::format("find {} recent", open ? "open" : "shut");
  for (const String &id : FIND::GET::recent()) line += " " + id;
  session.print(line);
}

const Flag filed = COMMANDS::offer({"find", "", ::TOLD, ::told});

}  // namespace
