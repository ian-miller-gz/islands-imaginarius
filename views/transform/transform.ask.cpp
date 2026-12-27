// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../../text.hpp"
#include "transform.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot ASKED = "transform.ask", ROW = "act.rasterize";
constexpr Whole YES = 0;

struct Asked {
  Whole document = 0;
  TOOLS::HANDLES::Mode mode = TOOLS::HANDLES::FREE;
  Flag agreed = false;
};
Asked asked;

auto drawn(const PICTURE::Picture &picture) -> Vector<Whole> {
  Vector<Whole> all;
  for (const Whole root : PICTURE::TREE::chosen(picture)) {
    const auto [from, count] = PICTURE::TREE::span(picture, root);
    for (Whole one = from; one < from + count; ++one)
      if (const PICTURE::Layer &layer = picture.layers[one];
          layer.form == PICTURE::TYPE || layer.form == PICTURE::SHAPE)
        all.push_back(layer.number);
  }
  return all;
}

auto rasterized(const PICTURE::Picture &picture) -> PICTURE::Edit {
  PICTURE::Picture after = picture;
  for (const Whole layer : ::drawn(picture))
    after = PICTURE::STACK::rasterized(after, layer).after;
  return PICTURE::edit(PICTURE::STACKED, picture, std::move(after), ::ROW);
}

void turned() {
  if (const Whole answer = QUESTION::taken(::ASKED); answer != NONE)
    answer == ::YES ? void(::asked.agreed = true) : void(::asked = {});
  if (!::asked.agreed) return;
  const Whole document = ::asked.document;
  if (!DOCUMENTS::GET::stands(document)) return void(::asked = {});
  if (TRANSFORM::GET::standing(document)) static_cast<void>(TRANSFORM::apply());
  if (POSED::GET::standing() || !DOCUMENTS::ready(document)) return;
  const PICTURE::Edit edit = ::rasterized(DOCUMENTS::GET::picture(document));
  if (DOCUMENTS::apply(document, edit) == DOCUMENTS::WAIT) return;
  const TOOLS::HANDLES::Mode mode = std::exchange(::asked, {}).mode;
  TRANSFORM::begin({.document = document, .mode = mode});
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::ASKED, .stage = TURN, .turn = ::turned});

}  // namespace

auto PHOTO::VIEWS::TRANSFORM::bends(TOOLS::HANDLES::Mode mode) -> Flag {
  return mode == TOOLS::HANDLES::DISTORT || mode == TOOLS::HANDLES::PERSPECTIVE;
}

void PHOTO::VIEWS::TRANSFORM::ask(Whole document, TOOLS::HANDLES::Mode mode) {
  ::asked = {document, mode};
  QUESTION::raise(
    ::ASKED,
    {.text = PHOTO::TEXT::get("transform.question"),
     .answers =
       {PHOTO::TEXT::get("transform.question.first"),
        PHOTO::TEXT::get("transform.question.cancel")}},
    BAR::at("edit"));
}

void PHOTO::VIEWS::TRANSFORM::raise(Whole document, TOOLS::HANDLES::Mode mode) {
  if (!GET::standing(document))
    begin({.document = document, .mode = mode});
  else if (act().even && bends(mode))
    ask(document, mode);
  else
    act().mode = mode;
}

auto PHOTO::VIEWS::TRANSFORM::GET::even() -> Flag { return act().even; }
