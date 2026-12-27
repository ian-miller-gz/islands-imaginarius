// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "tools.draft.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::DRAFT::Draft;

auto taken(Draft &draft, Whole tiles, const Window &view) -> Vector<Whole> {
  Vector<Flag> seen(draft.awaited.size());
  for (const Whole tile : met(draft.before.size, view)) seen[tile] = true;
  Vector<Whole> &stale = draft.stale;
  std::ranges::stable_partition(stale, [&](Whole tile) { return seen[tile]; });
  const auto end = stale.begin() + Integer(std::min(tiles, stale.size()));
  Vector<Whole> taken(stale.begin(), end);
  stale.erase(stale.begin(), end);
  for (const Whole tile : taken) draft.awaited[tile] = false;
  return taken;
}

auto laid(const Draft &draft, const Tile &under, const Rows &rows) -> Tile {
  if (draft.solid && rows == FULL) return draft.laid;
  return lay(under, rows, draft.laid, draft.ink.erase);
}

auto made(const Draft &draft, Whole tile) -> Tile {
  const Rows wanted = rows(draft.mask, tile);
  const Tile under = target(draft.before, tile);
  if (wanted == Rows{}) return under;
  const Tile made = ::laid(draft, under, wanted);
  return mixed(draft.before, tile, made, whole());
}

}  // namespace

auto PHOTO::TOOLS::DRAFT::turn(Draft &draft, Whole tiles, const Window &view)
  -> Vector<Whole> {
  Vector<Patch> patches;
  Vector<Whole> changed;
  for (const Whole tile : ::taken(draft, tiles, view)) {
    Tile laid = ::made(draft, tile);
    if (laid == target(draft.drawn, tile)) continue;
    patches.push_back({tile, std::move(laid)});
    changed.push_back(tile);
  }
  if (!patches.empty()) draft.drawn = put(draft.drawn, patches);
  return changed;
}
