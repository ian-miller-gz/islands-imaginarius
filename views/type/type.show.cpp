// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../disk.hpp"
#include "../../session.hpp"
#include "../../text.hpp"
#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TYPING::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace LETTERS = RECIPE::LETTERS;

constexpr Whole AFTER = 111;

auto kept() -> Flag {
  const TYPING::Act &now = act();
  if (!DOCUMENTS::GET::stands(now.document)) return false;
  if (now.layer == 0) return true;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(now.document);
  if (PICTURE::layer(picture, now.layer).number != now.layer) return false;
  if (picture.aimed != now.layer) DOCUMENTS::aim(now.document, now.layer);
  return true;
}

auto named() -> String {
  const TYPING::Act &now = act();
  const String name = TYPING::headed(now.edit.now.words);
  const String made = name.empty() ? PHOTO::TEXT::get("tool.type") : name;
  if (now.layer == 0) return made;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(now.document);
  const String &own = PICTURE::layer(picture, now.layer).facts.name;
  const String old = TYPING::headed(TYPING::word(*now.first, LETTERS::TEXT));
  return own == old || own == PHOTO::TEXT::get("tool.type") ? made : own;
}

void turned() {
  TYPING::Act &now = act();
  if (now.document == 0) return;
  if (!::kept()) return TYPING::forget();
  if (DOCUMENTS::GET::front() != now.document) TYPING::end(true);
  if (now.shown && !VECTOR::GET::standing(now.document))
    now.shown = false, now.due = true;
  if (now.due) TYPING::draw();
  if (now.document != 0 && now.ending && !now.due) TYPING::end(true);
}

const Flag filed = VIEWS::offer(
  Turn{.name = "type.show", .stage = TURN, .rank = ::AFTER, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::TYPING::draw() {
  Act &now = act();
  if (now.layer == 0 && blank(now.edit.now.words)) {
    if (now.shown) VECTOR::drop();
    now.shown = now.due = false;
    return;
  }
  const VECTOR::Answer answer =
    now.layer == 0
      ? VECTOR::add(now.document, PICTURE::TYPE, ::named(), now.rule)
      : VECTOR::change(now.document, now.rule, ::named());
  if (answer == VECTOR::REFUSED) return forget();
  now.due = answer == VECTOR::WAIT;
  now.shown = now.shown || !now.due;
}

void PHOTO::VIEWS::TYPING::refresh() {
  Act &now = act();
  now.rule = LETTERS::said(now.rule, LETTERS::TEXT, now.edit.now.words);
  now.laid = LETTERS::laid(*now.rule);
  now.due = true;
  stir();
}

void PHOTO::VIEWS::TYPING::stir() { act().struck = DISK::GET::clock(); }
