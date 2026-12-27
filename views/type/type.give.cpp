// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "../../session.hpp"
#include "../views.property.hpp"
#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace LETTERS = RECIPE::LETTERS;

constexpr Whole AFTER = 112;

struct Tried {
  Whole document = 0, layer = 0;
  PICTURE::Rule rule;
  Flag due = false;
};
Tried tried;

auto aimed() -> const PICTURE::Layer * {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return nullptr;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  const PICTURE::Layer &layer = PICTURE::layer(picture, picture.aimed);
  return layer.form == PICTURE::TYPE && layer.rule ? &layer : nullptr;
}

auto held() -> Flag {
  const Flag mixes =
    COLOUR::GET::standing() && COLOUR::GET::subject().kind == COLOUR::GIVEN;
  return mixes || GUI::GET::held(FACE::GET::page(OPTIONS::NAME)) ||
         GUI::GET::held(FACE::GET::page(PROPERTY::NAME)) ||
         RAISED::GET::stands("fonts");
}

void drawn() {
  const VECTOR::Answer answer = VECTOR::change(::tried.document, ::tried.rule);
  if (answer == VECTOR::REFUSED) ::tried = {};
  if (answer == VECTOR::OPEN) ::tried.due = false;
}

void turned() {
  if (::tried.document == 0) return;
  const PICTURE::Layer *layer = ::aimed();
  if (layer == nullptr || layer->number != ::tried.layer) {
    VECTOR::drop();
    return void(::tried = {});
  }
  if (::tried.due) return ::drawn();
  if (!VECTOR::GET::standing(::tried.document)) return void(::tried = {});
  if (::held()) return;
  const Flag same = *layer->rule == *::tried.rule;
  same ? VECTOR::drop() : VECTOR::land("act.type.changed");
  ::tried = {};
}

const Flag filed = VIEWS::offer(
  Turn{.name = "type.give", .stage = TURN, .rank = ::AFTER, .turn = ::turned});

}  // namespace

auto PHOTO::VIEWS::TYPING::current() -> PICTURE::Rule {
  if (act().document != 0) return act().rule;
  const PICTURE::Layer *layer = ::aimed();
  if (layer == nullptr) return fresh();
  return ::tried.layer == layer->number ? ::tried.rule : layer->rule;
}

void PHOTO::VIEWS::TYPING::give(const PICTURE::Rule &rule) {
  if (act().document != 0) {
    act().rule = rule;
    return refresh();
  }
  const PICTURE::Layer *layer = ::aimed();
  if (layer == nullptr) return void(next() = rule);
  ::tried = {DOCUMENTS::GET::front(), layer->number, rule, true};
}

void PHOTO::VIEWS::TYPING::face(const FONTS::Face &face) {
  const PICTURE::Rule before = current();
  faced() = true;
  next() = LETTERS::faced(next(), face);
  give(LETTERS::faced(before, face));
}

void PHOTO::VIEWS::TYPING::family(const String &name) {
  const auto book = FONTS::book();
  const FONTS::Face *near =
    FONTS::face(*book, name, word(*current(), LETTERS::STYLE));
  if (near != nullptr) face(*near);
}
