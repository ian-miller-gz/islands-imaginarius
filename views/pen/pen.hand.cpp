// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PEN::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FIGURE = RECIPE::FIGURE;

auto aimed(Whole document) -> const PICTURE::Layer * {
  if (!DOCUMENTS::GET::stands(document)) return nullptr;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const PICTURE::Layer &layer = PICTURE::layer(picture, picture.aimed);
  const Flag known = layer.form == PICTURE::SHAPE && layer.rule &&
                     RECIPE::VECTOR::figure(layer.rule->name) != nullptr;
  return known ? &layer : nullptr;
}

auto made() -> PICTURE::Rule {
  if (act().worn) return act().read;
  const PICTURE::Rule from =
    act().fresh || !act().read ? PEN::dressed() : act().read;
  return FIGURE::pathed(from, act().hand.path);
}

auto held() -> Flag {
  const Flag mixes =
    COLOUR::GET::standing() && COLOUR::GET::subject().kind == COLOUR::GIVEN;
  return act().worn &&
         (mixes || GUI::GET::held(FACE::GET::page(OPTIONS::NAME)));
}

void landed() {
  VECTOR::land(act().act);
  const PICTURE::Layer *layer = ::aimed(act().document);
  act().layer = layer ? layer->number : 0;
  act().read = layer ? layer->rule : nullptr;
  act().fresh = act().shown = act().worn = false;
}

}  // namespace

void PHOTO::VIEWS::PEN::follow() {
  Act &now = act();
  const Whole front = DOCUMENTS::GET::front();
  if (now.document != front) now = {.document = front};
  if (front == 0 || now.fresh || now.due || now.shown || now.pulls) return;
  const PICTURE::Layer *layer = ::aimed(front);
  if (layer == nullptr) {
    now = {.document = front};
    return;
  }
  if (now.layer != layer->number) now = {front, layer->number};
  if (now.read && (now.read == layer->rule || *now.read == *layer->rule))
    return;
  now.read = layer->rule;
  TOOLS::PEN::took(now.hand, RECIPE::VECTOR::path(*layer->rule));
}

void PHOTO::VIEWS::PEN::change(const String &act) {
  Act &now = PEN::act();
  const Flag freed = !now.fresh && now.read && now.read->name != FIGURE::PATH;
  now.act = freed ? "act.path.freed" : act;
  now.due = true;
}

void PHOTO::VIEWS::PEN::wear(const PICTURE::Rule &rule) {
  Act &now = act();
  if (now.pulls || (now.shown && !now.worn)) return;
  now.read = rule;
  now.act = "act.shape.changed";
  now.worn = now.due = true;
}

void PHOTO::VIEWS::PEN::turn() {
  Act &now = act();
  if (*hand() == '\0') return;
  if (now.shown && !VECTOR::GET::standing(now.document)) now = {};
  follow();
  if (now.document == 0 || waits()) return;
  if (now.due) {
    const PICTURE::Rule rule = ::made();
    const VECTOR::Answer answer =
      now.fresh
        ? VECTOR::add(now.document, PICTURE::SHAPE, named(now.document), rule)
        : VECTOR::change(now.document, rule);
    if (answer == VECTOR::REFUSED) return drop();
    if (answer == VECTOR::WAIT) return;
    now.due = false;
    now.shown = true;
  }
  if (now.shown && !now.pulls && !::held()) ::landed();
}
