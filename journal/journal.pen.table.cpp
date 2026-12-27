// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "journal.parts.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;
using namespace PHOTO::PICTURE;

auto entered(Pen &pen, const std::shared_ptr<const void> &one)
  -> std::pair<Whole, Flag> {
  const auto [found, made] = pen.known.try_emplace(one.get());
  JOURNAL::Known &known = found->second;
  if (!made && !known.tile.expired()) return {known.number, false};
  known = {one, ++pen.count};
  return {known.number, true};
}

auto alike(const Tiles &one, const Tiles &other) -> Flag {
  return one.table && one.table == other.table && one.size == other.size;
}

auto based(const Vector<Tiles> &tables, const Tiles &old, const Tiles &tiles)
  -> Whole {
  const auto same = [](const Tiles &wanted) {
    return [&wanted](const Tiles &one) { return ::alike(one, wanted); };
  };
  auto found = std::ranges::find_if(tables, same(tiles));
  if (found == tables.end() && tiles.table && old.size == tiles.size)
    found = std::ranges::find_if(tables, same(old));
  return Whole(found - tables.begin());
}

}  // namespace

auto PHOTO::JOURNAL::PARTS::numbered(Pen &pen, const Tile &tile) -> Whole {
  const auto [number, fresh] = ::entered(pen, tile);
  if (fresh) pen.owed.push_back({number, tile, nullptr});
  return number;
}

auto PHOTO::JOURNAL::PARTS::numbered(Pen &pen, const Shade &shade) -> Whole {
  const auto [number, fresh] = ::entered(pen, shade);
  if (fresh) pen.owed.push_back({number, nullptr, shade});
  return number;
}

auto PHOTO::JOURNAL::PARTS::known(const Picture &before) -> Known {
  Known known;
  for (const Layer &layer : before.layers) known.tables.push_back(layer.tiles);
  known.masks.push_back(before.selection);
  for (const Layer &layer : before.layers) known.masks.push_back(layer.mask);
  for (const Layer &layer : before.layers) {
    if (!layer.beyond) continue;
    known.tables.push_back(layer.beyond->tiles);
    known.masks.push_back(layer.beyond->mask);
  }
  for (const Saved &saved : before.saved) known.masks.push_back(saved.mask);
  if (!before.piece) return known;
  const Piece &piece = *before.piece;
  known.tables.insert(known.tables.end(), {piece.tiles, piece.hole.tiles});
  known.masks.insert(known.masks.end(), {piece.mask, piece.hole.selection});
  return known;
}

void PHOTO::JOURNAL::PARTS::table(
  Making &making, const Tiles &old, const Tiles &tiles) {
  auto &[pen, out, known] = making;
  const Whole from = ::based(known.tables, old, tiles);
  const Flag bare = from == known.tables.size();
  const Tiles base = bare ? Tiles{tiles.size, nullptr} : known.tables[from];
  BYTES::whole(out, bare ? 0 : from + 1);
  if (bare) BYTES::whole(out, tiles.size.w);
  if (bare) BYTES::whole(out, tiles.size.h);
  Vector<std::pair<Whole, Whole>> patches;
  if (base.table != tiles.table)
    for (Whole tile = 0; tile < PICTURE::tiles(tiles.size); ++tile)
      if (const Tile &laid = at(tiles, tile); laid != at(base, tile))
        patches.emplace_back(tile, laid ? numbered(pen, laid) : 0);
  BYTES::whole(out, patches.size());
  for (Whole least = 0; const auto &[tile, number] : patches) {
    BYTES::whole(out, tile - least);
    BYTES::whole(out, number);
    least = tile + 1;
  }
  known.tables.push_back(tiles);
}
