// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "properties";
constexpr STRING::Hot SET = "properties set <field> <number> [<page>]";
constexpr Whole LEAST = 4;

void told(SHELL::Session &session) { session.print(PROPERTY::GET::told()); }

void put(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < ::LEAST) return COMMANDS::refused(session, ::SET);
  const Whole page =
    said.size() > ::LEAST ? STRING::number<Whole>(said[::LEAST]) : 0;
  if (!PROPERTY::put(said[2], STRING::number<Float>(said[3]), page))
    return COMMANDS::refused(session, "no such number in Properties");
  ::told(session);
}

const Flag filed =
  COMMANDS::offer(
    {::NAME, "", "Prints what the panel Properties holds", ::told}) &&
  COMMANDS::offer({::NAME, "set", ::SET, ::put});

}  // namespace
