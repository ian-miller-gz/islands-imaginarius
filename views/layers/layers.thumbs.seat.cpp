// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../../recipe.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::LAYERS::THUMBS;

auto older(Slot &slot, const Row &row) -> Flag {
  const PICTURE::Layer &layer = row.layer;
  if (slot.stale || slot.size != layer.tiles.size) return true;
  if (plain(layer, slot.face))
    return slot.worn != RECIPE::FILLS::colour(*layer.rule);
  if (row.laid && slot.tried == nullptr) return false;
  const void *now = slot.face == PICTURE::MASK
                      ? static_cast<const void *>(layer.mask.get())
                      : layer.tiles.table.get();
  return std::exchange(slot.tried, row.laid ? nullptr : now) != now;
}

}  // namespace

auto PHOTO::VIEWS::LAYERS::THUMBS::seated(const Row &row, PICTURE::Face face)
  -> Slot & {
  const auto &[document, layer, laid] = row;
  auto &slots = store().slots;
  Whole at = found(document, layer.number, face);
  const Flag known = at != NONE;
  if (!known)
    at =
      Whole(std::ranges::min_element(slots, {}, &Slot::seen) - slots.begin());
  Slot &slot = slots[at];
  if (!known)
    slot = {.document = document, .layer = layer.number, .face = face};
  const PICTURE::Window seen = part(layer, face);
  const Flag same = slot.part.from == seen.from && slot.part.to == seen.to;
  slot.part = seen;
  if (::older(slot, row) || !known || !same) begin(slot, layer);
  slot.seen = store().turn;
  return slot;
}
