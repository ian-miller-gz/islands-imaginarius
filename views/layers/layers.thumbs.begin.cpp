// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../composite.hpp"
#include "../../recipe.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::LAYERS::THUMBS;
using PICTURE::Layer;
namespace THUMB = COMPOSITE::THUMB;

auto bare(const Slot &slot, const Layer &layer) -> Flag {
  return slot.face == PICTURE::BODY ? !layer.tiles.table : !layer.mask;
}

void coloured(Slot &slot, const Layer &layer) {
  const PICTURE::Size fit = THUMB::fit(slot.size, store().side);
  Layer small;
  small.tiles = PICTURE::filled(fit, RECIPE::FILLS::colour(*layer.rule));
  THUMB::lay(small, fit, {0, 0, fit.w, fit.h}, slot.cell, store().side);
  slot.owed.clear();
  slot.written = false;
}

}  // namespace

auto PHOTO::VIEWS::LAYERS::THUMBS::plain(const Layer &layer, PICTURE::Face face)
  -> Flag {
  return face == PICTURE::BODY && layer.form == PICTURE::FILL && layer.rule &&
         layer.rule->name == RECIPE::FILLS::SOLID;
}

void PHOTO::VIEWS::LAYERS::THUMBS::begin(Slot &slot, const Layer &layer) {
  const Whole side = store().side;
  slot.size = layer.tiles.size;
  slot.stale = false;
  slot.owed.clear();
  slot.cell.assign(side * side * sizeof(PICTURE::Colour), Byte{});
  slot.written = false;
  if (plain(layer, slot.face)) {
    slot.worn = RECIPE::FILLS::colour(*layer.rule);
    return ::coloured(slot, layer);
  }
  if (::bare(slot, layer)) return;
  const Flag body = slot.face == PICTURE::BODY;
  for (Whole tile = 0; tile < PICTURE::tiles(slot.size); ++tile)
    if (!body || PICTURE::at(layer.tiles, tile)) slot.owed.insert(tile);
}
