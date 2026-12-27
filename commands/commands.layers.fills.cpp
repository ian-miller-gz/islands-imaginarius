// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../recipe.hpp"
#include "../session.hpp"
#include "../text.hpp"
#include "../tools.hpp"
#include "commands.layer.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr STRING::Hot TOLD = "layer fill <solid | gradient>";
constexpr Whole COUNT = 3, WHAT = 2;

void filled(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const RECIPE::Row *row =
    said.size() == ::COUNT ? RECIPE::row("fill." + said[::WHAT]) : nullptr;
  if (row == nullptr) return COMMANDS::refused(session, ::TOLD);
  const String name = row->sheet.name, title = row->sheet.title;
  const Rule rule =
    name == RECIPE::FILLS::SOLID
      ? RECIPE::FILLS::solid(SESSION::COLOURS::GET::first())
      : RECIPE::made(name, SHEET::rest(row->sheet));
  COMMANDS::applied(session, [&](const Picture &picture) {
    return edit(
      STACKED, picture,
      TOOLS::COAT::added(
        picture, rule, TEXT::get(title), WORK::CREW::share(0.0f)),
      title);
  });
}

const Flag filed = COMMANDS::offer({"layer", "fill", ::TOLD, ::filled});

}  // namespace
