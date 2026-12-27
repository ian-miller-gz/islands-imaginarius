// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "../../text.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace JOINING = COMPOSITE::JOIN;

constexpr STRING::Hot NAME = "layers.flatten";
enum Answer { DISCARD, CANCEL };

Whole asked = 0;

auto hides(const PICTURE::Picture &picture) -> Flag {
  return std::ranges::any_of(
    picture.layers, [&picture](const PICTURE::Layer &layer) {
      return !PICTURE::TREE::shown(picture, layer);
    });
}

void ask() {
  QUESTION::raise(
    ::NAME,
    {.text = PHOTO::TEXT::get("flatten.question"),
     .answers =
       {PHOTO::TEXT::get("flatten.first"), PHOTO::TEXT::get("flatten.cancel")},
     .enter = ::DISCARD},
    BAR::at("layer"));
}

void heard() {
  if (QUESTION::taken(::NAME) == ::DISCARD) LAYERS::flat(::asked);
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::heard});

}  // namespace

void PHOTO::VIEWS::LAYERS::flatten(Whole document) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (JOINING::flat(picture).refusal != JOINING::NONE || !::hides(picture))
    return flat(document);
  ::asked = document;
  ::ask();
}
