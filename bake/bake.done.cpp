// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "bake.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto ruled(const BAKE::Work &work, const Vector<Patch> &patches) -> Picture {
  Picture after = work.before;
  const Whole found = place(after, after.aimed);
  if (found == NONE) return after;
  Layer &layer = after.layers[found];
  if (layer.form != FILL && layer.form != PICTURE::TYPE && layer.form != SHAPE)
    return after;
  layer.rule = work.want.rule;
  layer.tiles = with(layer.tiles, patches);
  return after;
}

}  // namespace

auto PHOTO::BAKE::done(Work &work) -> Picture {
  Vector<Patch> patches;
  for (const Vector<Patch> &made : work.made)
    patches.insert(patches.end(), made.begin(), made.end());
  if (work.want.kept) return ::ruled(work, patches);
  std::ranges::sort(patches, {}, &Patch::tile);
  Picture after = put(work.before, patches);
  return work.outer ? spread(*work.outer, std::move(after)) : after;
}
