// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../work.hpp"
#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot MISSING = "note.path";

auto shaped(const Picture &picture) -> PICTURE::Rule {
  const PICTURE::Layer &layer = PICTURE::layer(picture, picture.aimed);
  const Flag drawn =
    layer.form == PICTURE::TYPE || layer.form == PICTURE::SHAPE;
  if (!drawn || !layer.rule) FOOT::note(FOOT::TOLD, ::MISSING);
  return drawn ? layer.rule : nullptr;
}

void selected(Whole document, const PICTURE::Rule &rule) {
  static_cast<void>(SELECTION::take(
    document,
    PATH::cover(
      PATH::flat(RECIPE::VECTOR::path(*rule)), PATH::NONZERO,
      DOCUMENTS::GET::picture(document).size, true, WORK::CREW::share(0.0f)),
    TOOLS::SELECT::NEW, "act.path.selection"));
}

void filled(Whole document, const PICTURE::Rule &rule) {
  const PICTURE::Colour ink = SESSION::COLOURS::GET::first();
  PICTURE::Rule made = RECIPE::FIGURE::pathed(rule, RECIPE::VECTOR::path(*rule));
  made = RECIPE::VECTOR::with(
    made, "fill",
    {Float(ink.red), Float(ink.green), Float(ink.blue), Float(ink.alpha)});
  made = RECIPE::VECTOR::with(made, "stroke", {0, 0, 0, 0});
  const Picture &before = DOCUMENTS::GET::picture(document);
  Picture after = TOOLS::VECTOR::laid(
    PEN::grounded(before), made, WORK::CREW::share(0.0f));
  PICTURE::aim(after, before);
  static_cast<void>(DOCUMENTS::apply(
    document, PICTURE::edit(
                PICTURE::STACKED, before, std::move(after), "act.path.fill")));
}

}  // namespace

void PHOTO::VIEWS::PEN::acted(std::string_view field) {
  static_cast<void>(end());
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0 || !PIECE::GET::idle(front) || !DOCUMENTS::ready(front)) return;
  const PICTURE::Rule rule = ::shaped(DOCUMENTS::GET::picture(front));
  if (!rule) return;
  if (field == "selection") ::selected(front, rule);
  if (field == "paint") ::filled(front, rule);
  if (field == "along") PEN::stroke(front, rule);
}

auto PHOTO::VIEWS::PEN::grounded(Picture picture) -> Picture {
  const Whole from = PICTURE::place(picture, picture.aimed);
  for (Whole at = from; at-- > 0;) {
    const PICTURE::Layer &layer = picture.layers[at];
    if (layer.form != PICTURE::PIXEL) continue;
    if (!PICTURE::TREE::shown(picture, layer.number)) continue;
    Picture made = picture;
    PICTURE::aim(made, layer.number, {}, PICTURE::BODY);
    if (PICTURE::barred(made, made.aimed).layer == NONE) return made;
  }
  return PICTURE::STACK::added(picture, PICTURE::STACK::blank(picture)).after;
}
