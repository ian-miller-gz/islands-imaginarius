// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <unordered_set>

#include "history.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using Held = std::unordered_set<const void *>;

struct Parts {
  Vector<const Tiles *> tables;
  Vector<const Cover *> masks;
};

auto parts(const Picture &picture) -> Parts {
  Parts parts;
  for (const Layer &layer : picture.layers)
    parts.tables.push_back(&layer.tiles);
  for (const Layer &layer : picture.layers)
    parts.masks.push_back(layer.mask.get());
  for (const Layer &layer : picture.layers) {
    if (!layer.beyond) continue;
    parts.tables.push_back(&layer.beyond->tiles);
    parts.masks.push_back(layer.beyond->mask.get());
  }
  parts.masks.push_back(picture.selection.get());
  for (const Saved &saved : picture.saved)
    parts.masks.push_back(saved.mask.get());
  if (!picture.piece) return parts;
  const Piece &piece = *picture.piece;
  parts.tables.insert(parts.tables.end(), {&piece.tiles, &piece.hole.tiles});
  parts.masks.insert(
    parts.masks.end(), {piece.mask.get(), piece.hole.selection.get()});
  return parts;
}

template <typename Table>
auto fresh(
  const Vector<const Table *> &tables, const Vector<const Table *> &before,
  Held &known, Whole &bytes) -> Held {
  Held held;
  for (const Table *one : tables) {
    if (one == nullptr || !one->table) continue;
    if (!known.insert(one->table.get()).second) continue;
    bytes += one->table->size() * sizeof(one->table->front());
    for (const auto &tile : *one->table)
      if (tile && tile.use_count() == 1)
        bytes += sizeof(*tile);
      else if (tile)
        held.insert(tile.get());
  }
  for (const Table *one : before) {
    if (one == nullptr || !one->table || held.empty()) continue;
    for (const auto &tile : *one->table) held.erase(tile.get());
  }
  return held;
}

auto value(const Picture &picture) -> Whole {
  return sizeof(Picture) + picture.layers.size() * sizeof(Layer) +
         picture.palette.swatches.size() * sizeof(PALETTE::Swatch);
}

}  // namespace

auto PHOTO::HISTORY::weight(const Edit &edit) -> Whole {
  const Parts before = ::parts(edit.before), after = ::parts(edit.after);
  Whole bytes = ::value(edit.before) + ::value(edit.after);
  Held known{nullptr};
  for (const Tiles *held : before.tables) known.insert(held->table.get());
  for (const Cover *held : before.masks)
    if (held != nullptr) known.insert(held->table.get());
  const Held tiles = ::fresh(after.tables, before.tables, known, bytes);
  const Held shades = ::fresh(after.masks, before.masks, known, bytes);
  return bytes + tiles.size() * sizeof(Pixels) + shades.size() * sizeof(Cells);
}
