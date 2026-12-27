// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../recipe.hpp"
#include "../../session.hpp"
#include "../../text.hpp"
#include "layers.fills.hpp"
#include "layers.lines.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;

void PHOTO::VIEWS::LAYERS::FILLS::solid(Whole document) {
  if (SESSION::DOCUMENTS::GET::picture(document).layers.size() >= PICTURE::LAYERS)
    return FOOT::note(FOOT::TOLD, "note.limit");
  static_cast<void>(act(document, [document] {
    begin(document, 0, SESSION::COLOURS::GET::first());
  }));
}

void PHOTO::VIEWS::LAYERS::FILLS::mix(Whole document, Whole layer) {
  const PICTURE::Layer &held =
    PICTURE::layer(SESSION::DOCUMENTS::GET::picture(document), layer);
  if (held.form != PICTURE::FILL || !held.rule) return;
  if (held.facts.locked) return FOOT::note(FOOT::TOLD, "note.locked");
  static_cast<void>(act(document, [document, held] {
    if (SESSION::DOCUMENTS::GET::picture(document).aimed != held.number)
      SESSION::DOCUMENTS::choose(document, held.number, {}, PICTURE::BODY);
    begin(document, held.number, RECIPE::FILLS::colour(*held.rule));
  }));
}

auto PHOTO::VIEWS::LAYERS::FILLS::seat() -> String {
  const Whole first = GUI::GET::first(LAYERS::GET::page(), LIST);
  const Whole line = LAYERS::line(shown().aimed);
  const Flag seen = line != NONE && line >= first;
  return seen ? LAYERS::GET::seat(line - first) + ".rim" : String();
}

auto PHOTO::VIEWS::LAYERS::FILLS::coloured(
  const PICTURE::Picture &picture, Whole layer, PHOTO::PALETTE::Colour colour)
  -> PICTURE::Picture {
  const PICTURE::Rule rule = RECIPE::FILLS::solid(colour);
  if (layer != 0) return TOOLS::COAT::remade(picture, rule, WORK::alone());
  const String title = PHOTO::TEXT::get(RECIPE::row(rule->name)->sheet.title);
  return TOOLS::COAT::added(picture, rule, title, WORK::alone());
}
