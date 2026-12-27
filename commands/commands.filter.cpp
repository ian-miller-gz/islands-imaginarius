// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../views.hpp"
#include "commands.hpp"
#include "commands.recipe.hpp"

namespace {
using namespace PHOTO;

constexpr STRING::Hot NAME = "filter", MENU = "filter.";
constexpr STRING::Hot TOLD = "filter <name> [<field> <number>...]...";

auto ours(const RECIPE::Row &row) -> Flag {
  return std::string_view(row.menu).starts_with(::MENU);
}

void listed(SHELL::Session &session) {
  for (const RECIPE::Row &row : RECIPE::rows())
    if (::ours(row)) session.print(COMMANDS::RECIPES::stated(row));
}

void worked(SHELL::Session &session) {
  session.print(COMMANDS::RECIPES::work(::NAME));
}

void applied(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < 2) return COMMANDS::refused(session, ::TOLD);
  const RECIPE::Row *row = RECIPE::row(said[1]);
  if (row == nullptr || !::ours(*row))
    return COMMANDS::refused(session, "no filter " + said[1]);
  const auto values = COMMANDS::RECIPES::read(*row, said, 2);
  if (!values)
    return COMMANDS::refused(session, COMMANDS::RECIPES::stated(*row));
  const PICTURE::Rule rule = RECIPE::made(row->sheet.name, *values);
  if (!COMMANDS::RECIPES::apply(rule, row->sheet.title))
    COMMANDS::refused(session, "the picture is not free");
}

void again(SHELL::Session &session) {
  if (VIEWS::FORM::GET::last().name.empty())
    return COMMANDS::refused(session, "no filter was applied yet");
  VIEWS::FORM::repeat();
}

const Flag filed =
  COMMANDS::offer({::NAME, "", ::TOLD, ::applied}) &&
  COMMANDS::offer({::NAME, "list", "Prints every filter", ::listed}) &&
  COMMANDS::offer({::NAME, "last", "Applies the last one again", ::again}) &&
  COMMANDS::offer({::NAME, "work", "Prints how far the last one is", ::worked});

}  // namespace
