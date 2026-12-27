// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.lit.hpp"
#include "layers.order.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Float LONG = 0.7f;

LAYERS::Lit now;

void refused(Whole document, const PICTURE::Bar &bar) {
  if (!bar.made) LAYERS::light(document, bar.layer, !bar.hidden);
}

auto gone() -> Flag {
  const PICTURE::Picture &picture =
    SESSION::DOCUMENTS::GET::picture(::now.document);
  return PICTURE::place(picture, ::now.layer) == NONE;
}

const Flag filed =
  SESSION::DOCUMENTS::offer({.name = "layers.lit", .refused = ::refused});

}  // namespace

void PHOTO::VIEWS::LAYERS::light(Whole document, Whole layer, Flag lock) {
  ::now = {document, layer, lock, ::LONG};
  reveal(document, layer);
}

auto PHOTO::VIEWS::LAYERS::lit() -> const Lit & { return ::now; }

auto PHOTO::VIEWS::LAYERS::lit(const PICTURE::Layer &layer, Flag lock) -> Flag {
  return ::now.left > 0.0f && ::now.layer == layer.number &&
         ::now.lock == lock &&
         ::now.document == SESSION::DOCUMENTS::GET::front();
}

void PHOTO::VIEWS::LAYERS::dimmed() {
  if (::gone()) ::now.left = 0.0f;
  const Flag lights = ::now.left > 0.0f;
  tell(
    {.taker = GET::taker(),
     .first = GUI::GET::first(GET::page(), LIST),
     .lit = lights ? ::now.layer : 0,
     .lock = ::now.lock,
     .carried = carried().layer});
  ::now.left = std::max(::now.left - VIEWS::GET::seconds(), 0.0f);
}
