// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "shape.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole AFTER = 112;

struct Tried {
  Whole document = 0, layer = 0;
  PICTURE::Rule rule;
  Flag due = false;
};
Tried tried;

auto aimed() -> const PICTURE::Layer * {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0 || SHAPE::act().document != 0) return nullptr;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  const PICTURE::Layer &layer = PICTURE::layer(picture, picture.aimed);
  return layer.form == PICTURE::SHAPE && layer.rule ? &layer : nullptr;
}

auto held() -> Flag {
  const Flag mixes =
    COLOUR::GET::standing() && COLOUR::GET::subject().kind == COLOUR::GIVEN;
  return mixes || GUI::GET::held(FACE::GET::page(OPTIONS::NAME));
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
  same ? VECTOR::drop() : VECTOR::land("act.shape.changed");
  ::tried = {};
}

const Flag filed = VIEWS::offer(
  Turn{.name = "shape.give", .stage = TURN, .rank = ::AFTER, .turn = ::turned});

}  // namespace

auto PHOTO::VIEWS::SHAPE::current() -> PICTURE::Rule {
  const PICTURE::Layer *layer = ::aimed();
  if (layer == nullptr) return nullptr;
  return ::tried.layer == layer->number ? ::tried.rule : layer->rule;
}

void PHOTO::VIEWS::SHAPE::give(const PICTURE::Rule &rule) {
  if (const PICTURE::Layer *layer = ::aimed())
    ::tried = {DOCUMENTS::GET::front(), layer->number, rule, true};
}
