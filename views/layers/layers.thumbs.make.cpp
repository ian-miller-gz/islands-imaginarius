// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::LAYERS::THUMBS;
using PICTURE::Layer;
namespace THUMB = COMPOSITE::THUMB;

void laid(Slot &slot, const Layer &layer, const THUMB::Part &part) {
  const Whole side = store().side;
  if (slot.face == PICTURE::BODY)
    THUMB::lay(layer, layer.tiles.size, part, slot.cell, side);
  else if (layer.mask)
    THUMB::lay(*layer.mask, part, slot.cell, side);
  slot.written = false;
}

}  // namespace

auto PHOTO::VIEWS::LAYERS::THUMBS::make(
  Slot &slot, const Layer &layer, Whole most) -> Whole {
  const Whole side = store().side;
  if (slot.owed.empty() || most == 0) return 0;
  if (close(slot)) return near(slot, layer);
  const Whole level = slot.tried == nullptr ? coarse(slot.size) : 0;
  if (level > 0) {
    const PICTURE::Picture *half = halved(slot, level);
    if (half == nullptr) return 0;
    const auto [w, h] = THUMB::fit(slot.size, side);
    ::laid(slot, PICTURE::layer(*half, slot.layer), {0, 0, w, h});
    slot.owed.clear();
    return PICTURE::tiles(half->size);
  }
  Whole read = 0;
  while (!slot.owed.empty() && read < most) {
    const THUMB::Part part = THUMB::part(slot.size, side, *slot.owed.begin());
    ::laid(slot, layer, part);
    const Vector<Whole> tiles = THUMB::read(slot.size, side, part);
    for (const Whole tile : tiles)
      if (THUMB::part(slot.size, side, tile) == part) slot.owed.erase(tile);
    read += tiles.size();
  }
  return read;
}
