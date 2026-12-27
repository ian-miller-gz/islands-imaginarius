// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "picture.edit.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto settled(const Tiles &before, const Tiles &after) -> Tiles {
  if (before.size != after.size || !after.table) return after;
  if (before.table == after.table) return before;
  Vector<Tile> table = *after.table;
  Flag changed = false;
  for (Whole tile = 0; tile < table.size(); ++tile) {
    const Tile &old = at(before, tile);
    if (alike(old, table[tile]))
      table[tile] = old;
    else
      changed = true;
  }
  if (!changed) return before;
  return {after.size, std::make_shared<const Vector<Tile>>(std::move(table))};
}

template <typename Value>
void settle(const Value &before, Value &after) {
  if (alike(before, after)) after = before;
}

void unveil(Layer &layer) {
  if (layer.mask || !layer.beyond || !layer.beyond->mask) return;
  const Beyond bare{layer.beyond->from, layer.beyond->tiles, nullptr};
  layer.beyond =
    bare.tiles.table ? std::make_shared<const Beyond>(bare) : nullptr;
}

void settle(const Picture &before, Layer &layer) {
  ::unveil(layer);
  const Whole found = place(before, layer.number);
  if (found == NONE) return;
  const Layer &old = before.layers[found];
  layer.tiles = ::settled(old.tiles, layer.tiles);
  ::settle(old.mask, layer.mask);
  ::settle(old.rule, layer.rule);
  ::settle(old.beyond, layer.beyond);
  if (old.effects.size() != layer.effects.size()) return;
  for (Whole each = 0; each < old.effects.size(); ++each)
    ::settle(old.effects[each], layer.effects[each]);
}

auto empty(const Selection &selection) -> Flag {
  return selection && selection->rest == 0 && !selection->table;
}

}  // namespace

auto PHOTO::PICTURE::edit(
  Kind kind, const Picture &before, Picture after, String act) -> Edit {
  for (Layer &layer : after.layers) ::settle(before, layer);
  if (after.face != QUICK && ::empty(after.selection))
    after.selection = nullptr;
  ::settle(before.selection, after.selection);
  ::settle(before.piece, after.piece);
  aim(after, after);
  return {kind, before, std::move(after), {}, std::move(act)};
}

void PHOTO::PICTURE::aim(
  Picture &picture, Whole aimed, Vector<Whole> chosen, Face face) {
  if (place(picture, aimed) != NONE) picture.aimed = aimed;
  std::erase_if(chosen, [&picture](Whole layer) {
    return layer == picture.aimed || place(picture, layer) == NONE;
  });
  picture.chosen = std::move(chosen);
  const Flag bare = !layer(picture, picture.aimed).mask;
  picture.face = face == MASK && bare ? BODY : face;
}

void PHOTO::PICTURE::aim(Picture &picture, const Picture &from) {
  aim(picture, from.aimed, from.chosen, from.face);
}
