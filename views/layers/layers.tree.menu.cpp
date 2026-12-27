// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "../views.discard.hpp"
#include "layers.tree.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

auto picture() -> const Picture & { return DOCUMENTS::GET::picture(::front()); }

auto idle() -> Flag { return ::front() != 0 && PIECE::GET::idle(::front()); }

auto aimed() -> const PICTURE::Layer & {
  return PICTURE::layer(::picture(), ::picture().aimed);
}

template <void (*ACT)(Whole)>
void acted() {
  if (::front() != 0) ACT(::front());
}

void erased(Whole document) {
  LAYERS::discard(document, {LAYERS::PAGE, LAYERS::DELETES});
}

auto on() -> Flag { return ::idle() && ::aimed().facts.clipped; }

auto several() -> Flag { return ::idle() && ::picture().layers.size() > 1; }

auto clips() -> Flag {
  return ::on() || (::idle() &&
                    PICTURE::STACK::clippable(::picture(), ::picture().aimed));
}

auto parts() -> Flag { return ::idle() && ::aimed().form == PICTURE::GROUP; }

auto made() -> Flag {
  const PICTURE::Form form = ::idle() ? ::aimed().form : PICTURE::PIXEL;
  return form == PICTURE::FILL || form == PICTURE::TYPE ||
         form == PICTURE::SHAPE;
}

auto lettered() -> Flag {
  return ::idle() && ::aimed().form == PICTURE::TYPE;
}

constexpr STRING::Hot ROW = LAYERS::ROW, WORD = LAYERS::WORD;

const MENU::Row ROWS[] = {
  {ROW, "layer.delete", 40, ::acted<::erased>, ::several},
  {ROW, "layer.clip", 100, ::acted<LAYERS::clip>, ::clips, ::on, LAYERS::CLIPS},
  {ROW, "layer.rasterize", 120, ::acted<LAYERS::rasterize>, ::made},
  {ROW, "layer.group", 200, ::acted<LAYERS::gather>, ::idle, nullptr,
   LAYERS::GATHERS},
  {ROW, "layer.ungroup", 210, ::acted<LAYERS::ungroup>, ::parts, nullptr,
   LAYERS::PARTS},
  {WORD, "layer.delete", 50, ::acted<LAYERS::discard>, ::several},
  {WORD, "layer.clip", 220, ::acted<LAYERS::clip>, ::clips, ::on,
   LAYERS::CLIPS},
  {WORD, "layer.group", 310, ::acted<LAYERS::gather>, ::idle, nullptr,
   LAYERS::GATHERS},
  {WORD, "layer.ungroup", 320, ::acted<LAYERS::ungroup>, ::parts, nullptr,
   LAYERS::PARTS},
  {WORD, "layer.rasterize", 510, ::acted<LAYERS::rasterize>, ::made},
  {"type", "layer.rasterize", 310, ::acted<LAYERS::rasterize>, ::lettered}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace
