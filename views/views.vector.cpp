// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.vector.hpp"

#include <string_view>

#include "../session.hpp"
#include "../work.hpp"
#include "views.foot.hpp"
#include "views.surface.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace MAKER = TOOLS::VECTOR;

constexpr STRING::Hot NAME = "vector", LIMIT = "note.limit";

PICTURE::Kind kind = PICTURE::STACKED;

auto opened(Whole document, Flag drawn) -> VECTOR::Answer {
  if (VECTOR::GET::standing(document)) return TRIAL::OPEN;
  return TRIAL::open(document, ::NAME, drawn);
}

auto changeable(Whole document) -> Flag {
  if (!DOCUMENTS::GET::stands(document)) return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const PICTURE::Layer &layer = PICTURE::layer(picture, picture.aimed);
  if (layer.form != PICTURE::TYPE && layer.form != PICTURE::SHAPE) return false;
  if (!layer.facts.locked && !layer.facts.paint) return layer.rule != nullptr;
  DOCUMENTS::refuse(document, {.layer = layer.number, .locked = true});
  return false;
}

void shown(PICTURE::Kind kind, PICTURE::Picture picture) {
  ::kind = kind;
  TRIAL::show(std::move(picture));
}

}  // namespace

auto PHOTO::VIEWS::VECTOR::add(
  Whole document, PICTURE::Form form, const String &name,
  const PICTURE::Rule &rule) -> Answer {
  const Answer answer = ::opened(document, false);
  if (answer != OPEN) return answer;
  const PICTURE::Picture &before = TRIAL::GET::before();
  if (before.layers.size() >= PICTURE::LAYERS) {
    FOOT::note(FOOT::TOLD, ::LIMIT);
    drop();
    return REFUSED;
  }
  ::shown(
    PICTURE::STACKED,
    MAKER::added(before, form, name, rule, WORK::CREW::share(0.0f)));
  return OPEN;
}

auto PHOTO::VIEWS::VECTOR::change(
  Whole document, const PICTURE::Rule &rule, const String &name) -> Answer {
  if (!::changeable(document)) return REFUSED;
  const Answer answer = ::opened(document, false);
  if (answer != OPEN) return answer;
  PICTURE::Picture after =
    MAKER::remade(TRIAL::GET::before(), rule, WORK::CREW::share(0.0f));
  if (!name.empty())
    after.layers[PICTURE::place(after, after.aimed)].facts.name = name;
  ::shown(PICTURE::STACKED, std::move(after));
  return OPEN;
}

auto PHOTO::VIEWS::VECTOR::paint(Whole document, const PICTURE::Rule &rule)
  -> Answer {
  const Answer answer = ::opened(document, true);
  if (answer == OPEN)
    ::shown(
      PICTURE::LAID,
      MAKER::laid(TRIAL::GET::before(), rule, WORK::CREW::share(0.0f)));
  return answer;
}

void PHOTO::VIEWS::VECTOR::land(const String &act) {
  if (GET::standing(TRIAL::GET::document())) TRIAL::land(::kind, act);
}

void PHOTO::VIEWS::VECTOR::drop() {
  if (GET::standing(TRIAL::GET::document())) static_cast<void>(TRIAL::drop());
}

auto PHOTO::VIEWS::VECTOR::GET::standing(Whole document) -> Flag {
  return document != 0 && TRIAL::GET::document() == document &&
         std::string_view(TRIAL::GET::whose()) == ::NAME;
}
