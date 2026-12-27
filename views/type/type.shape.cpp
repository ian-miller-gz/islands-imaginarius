// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "../../work.hpp"
#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot MENU = "type";

auto able() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  const PICTURE::Rule rule = VECTOR::GET::rule();
  return front != 0 && rule && rule->name == TYPING::NAME &&
         PIECE::GET::idle(front);
}

auto yields(Whole document, const PICTURE::Layer &layer) -> Flag {
  if (!layer.facts.locked && !layer.facts.paint) return true;
  DOCUMENTS::refuse(document, {.layer = layer.number, .locked = true});
  return false;
}

void shaped() {
  const Whole front = DOCUMENTS::GET::front();
  const PICTURE::Picture &before = DOCUMENTS::GET::picture(front);
  const PICTURE::Layer &layer = PICTURE::layer(before, before.aimed);
  if (!layer.rule || !::yields(front, layer)) return;
  const PICTURE::Rule rule =
    RECIPE::FIGURE::pathed(layer.rule, RECIPE::VECTOR::path(*layer.rule));
  PICTURE::Picture after = before;
  after.layers[PICTURE::place(after, after.aimed)].form = PICTURE::SHAPE;
  after = TOOLS::VECTOR::remade(after, rule, WORK::CREW::share(0.0f));
  static_cast<void>(DOCUMENTS::apply(
    front, PICTURE::edit(
             PICTURE::STACKED, before, std::move(after), "act.type.shape")));
}

const Flag filed = MENU::offer(
  MENU::Row{
    .menu = ::MENU,
    .id = "type.shape",
    .rank = 320,
    .act = ::shaped,
    .able = ::able});

}  // namespace
