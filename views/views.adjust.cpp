// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.adjust.hpp"

#include <utility>

#include "../session.hpp"
#include "../text.hpp"
#include "views.foot.hpp"
#include "views.trial.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "adjust", TITLE = ".title", LIMIT = "note.limit";

auto found(const String &recipe) -> const RECIPE::Row * {
  const RECIPE::Row *row = RECIPE::row(recipe);
  return row != nullptr && row->use == RECIPE::ADJUST ? row : nullptr;
}

void named(const Picture &before, Edit &edit, const String &recipe) {
  Vector<String> names;
  for (const Layer &layer : before.layers) names.push_back(layer.facts.name);
  for (Layer &layer : edit.after.layers)
    if (layer.number == edit.after.aimed)
      layer.facts.name =
        PALETTE::NAMES::next(names, TEXT::get(recipe + ::TITLE));
}

}  // namespace

auto PHOTO::VIEWS::ADJUST::lay(
  Whole document, const String &recipe, SHEET::Values values) -> Flag {
  if (::found(recipe) == nullptr) return false;
  if (TRIAL::open(document, ::NAME) != TRIAL::OPEN) return false;
  TRIAL::show(BAKE::Want{.rule = RECIPE::made(recipe, std::move(values))});
  TRIAL::land(LAID, recipe + ::TITLE);
  return true;
}

auto PHOTO::VIEWS::ADJUST::add(
  Whole document, const String &recipe, SHEET::Values values) -> Flag {
  const RECIPE::Row *row = ::found(recipe);
  if (row == nullptr || !row->layered || document == 0) return false;
  const Picture &picture = DOCUMENTS::GET::picture(document);
  if (picture.layers.size() >= STACK::MOST) {
    FOOT::note(FOOT::TOLD, ::LIMIT);
    return false;
  }
  if (!DOCUMENTS::ready(document)) return false;
  const Picture before = DOCUMENTS::GET::picture(document);
  Edit edit = STACK::made(
    before, ADJUSTMENT, RECIPE::made(recipe, std::move(values)));
  ::named(before, edit, recipe);
  edit.act = recipe + ::TITLE;
  return DOCUMENTS::apply(document, std::move(edit)) == DOCUMENTS::LAID;
}
