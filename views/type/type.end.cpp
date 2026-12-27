// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../session.hpp"
#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TYPING::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace LETTERS = RECIPE::LETTERS;

constexpr STRING::Hot MISSING = "note.font";

void emptied(Whole document, Whole layer) {
  VECTOR::drop();
  PICTURE::Edit edit =
    PICTURE::STACK::removed(DOCUMENTS::GET::picture(document), layer);
  edit.act = "act.type.removed";
  static_cast<void>(DOCUMENTS::apply(document, std::move(edit)));
}

void landed() {
  const TYPING::Act &now = act();
  if (now.layer == 0) return VECTOR::land("act.type");
  if (TYPING::blank(now.edit.now.words))
    return ::emptied(now.document, now.layer);
  *now.rule == *now.first ? VECTOR::drop() : VECTOR::land("act.type.changed");
}

void stood() {
  ROSTER::lend(&TYPING::tool(true));
  TYPING::stir();
}

}  // namespace

void PHOTO::VIEWS::TYPING::begin(Whole document, PATH::Point at) {
  act() = {.document = document};
  act().rule = RECIPE::VECTOR::moved(fresh(), Float(at.x), Float(at.y));
  act().laid = LETTERS::laid(*act().rule);
  ::stood();
}

auto PHOTO::VIEWS::TYPING::enter(Whole document, Whole layer) -> Flag {
  const PICTURE::Layer &one =
    PICTURE::layer(DOCUMENTS::GET::picture(document), layer);
  if (one.number != layer || one.form != PICTURE::TYPE || !one.rule)
    return false;
  if (one.facts.locked || one.facts.paint) {
    DOCUMENTS::refuse(document, {.layer = layer, .locked = true});
    return false;
  }
  const PICTURE::Rule rule = one.rule;
  const String words = word(*rule, LETTERS::TEXT);
  DOCUMENTS::aim(document, layer);
  act() = {.document = document, .layer = layer, .rule = rule, .first = rule};
  seat(act().edit = {.now = {words}}, words.size(), words.size());
  if (!LETTERS::stands(*rule)) {
    FOOT::note(FOOT::TOLD, ::MISSING, {word(*rule, LETTERS::FAMILY)});
    act().rule = LETTERS::faced(rule, FONTS::first(*FONTS::book()));
    act().first = act().rule;
  }
  act().laid = LETTERS::laid(*act().rule);
  ::stood();
  return true;
}

auto PHOTO::VIEWS::TYPING::open(Whole document, Whole layer) -> Flag {
  end(true);
  if (!DOCUMENTS::GET::stands(document) || act().document != 0) return false;
  ROSTER::take(NAME);
  if (!enter(document, layer)) return false;
  seat(act().edit, act().edit.now.words.size(), 0);
  return true;
}

void PHOTO::VIEWS::TYPING::end(Flag kept) {
  Act &now = act();
  if (now.document == 0) return;
  if (!kept) VECTOR::drop();
  if (!kept) return forget();
  if (now.due) draw();
  if (now.document == 0) return;
  now.ending = now.due;
  if (now.ending) return;
  if (now.shown || now.layer != 0) ::landed();
  forget();
}

void PHOTO::VIEWS::TYPING::forget() {
  act() = {};
  WIRE::hide(NAME);
  ROSTER::lend(nullptr);
}
