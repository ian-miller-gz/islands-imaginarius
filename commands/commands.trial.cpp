// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "trial";
constexpr STRING::Hot SHOWN = "trial show <recipe> [<number>...]";
constexpr Whole RECIPE = 2, VALUES = 3;

void told(SHELL::Session &session) {
  const Whole document = TRIAL::GET::document();
  if (document == 0) return session.print("trial none");
  const PICTURE::Picture &shown = TRIAL::GET::shown(SPLIT::GET::focus());
  session.print(
    std::format(
      "trial {} document {} {} level {} digest {:08x}", TRIAL::GET::whose(),
      document, TRIAL::GET::landing() ? "landing" : "shown", shown.level,
      PICTURE::digest(shown)));
}

auto asked(const Vector<String> &said) -> PICTURE::Rule {
  if (said.size() <= ::RECIPE || !RECIPE::row(said[::RECIPE])) return nullptr;
  SHEET::Values values;
  for (Whole place = ::VALUES; place < said.size(); ++place)
    values.push_back(STRING::number<Float>(said[place]));
  return RECIPE::made(said[::RECIPE], values);
}

void shown(SHELL::Session &session) {
  const PICTURE::Rule rule = ::asked(session.arguments);
  if (!rule) return COMMANDS::refused(session, ::SHOWN);
  if (!TRIAL::GET::standing()) {
    const TRIAL::Answer answer =
      TRIAL::open(DOCUMENTS::GET::front(), "trial.command");
    if (answer != TRIAL::OPEN)
      return COMMANDS::refused(session, "the picture is not free");
  }
  TRIAL::show(BAKE::Want{.rule = rule});
}

void landed(SHELL::Session &) { TRIAL::land(PICTURE::LAID, "act.laid"); }

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints what is tried", ::told}) &&
  COMMANDS::offer({::NAME, "show", ::SHOWN, ::shown}) &&
  COMMANDS::offer(
    {::NAME, "rest", "Shows the picture as it was",
     [](SHELL::Session &) { TRIAL::rest(); }}) &&
  COMMANDS::offer({::NAME, "land", "Makes it an edit", ::landed}) &&
  COMMANDS::offer({::NAME, "drop", "Gives it up", [](SHELL::Session &) {
                     static_cast<void>(TRIAL::drop());
                   }});

}  // namespace
