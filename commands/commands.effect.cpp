// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../recipe.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.layer.hpp"
#include "commands.recipe.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr STRING::Hot NAME = "layer", HEAD = "style.";
constexpr STRING::Hot TOLD = "layer effect <name> [<field> <number>...]";
constexpr STRING::Hot NONE = "none";
constexpr Whole EFFECT = 2, FIELDS = 3;

void effected(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const String name = said.size() > ::EFFECT ? said[::EFFECT] : "";
  if (name == ::NONE)
    return COMMANDS::applied(session, [](const Picture &picture) {
      return STACK::styled(picture, picture.aimed, {});
    });
  const RECIPE::Row *row = RECIPE::row(::HEAD + name);
  if (row == nullptr) return COMMANDS::refused(session, ::TOLD);
  const auto values = COMMANDS::RECIPES::read(*row, said, ::FIELDS);
  if (!values)
    return COMMANDS::refused(session, COMMANDS::RECIPES::stated(*row).c_str());
  COMMANDS::applied(session, [&](const Picture &picture) {
    const Layer &layer = PICTURE::layer(picture, picture.aimed);
    if (!VIEWS::STYLE::GET::able(layer)) return edit(STACKED, picture, picture);
    return STACK::styled(
      picture, layer.number,
      RECIPE::STYLE::put(
        layer.effects, RECIPE::made(row->sheet.name, *values)));
  });
}

const Flag filed = COMMANDS::offer({::NAME, "effect", ::TOLD, ::effected});

}  // namespace
