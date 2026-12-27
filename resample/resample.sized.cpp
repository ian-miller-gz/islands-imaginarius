// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <memory>

#include "../cartridge.hpp"
#include "resample.stretch.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;

struct Desk {
  Block block;
  Dots dots;
};

template <class Plane, class Keep>
void made(
  std::span<const Plane> from, const Stretch &stretch, const WORK::Share &share,
  const Keep &keep) {
  const Plane &plane = from[stretch.level];
  const PICTURE::Window all = PICTURE::window(plane.size);
  const auto gathered = [&](Block &block, const PICTURE::Window &window) {
    return gather(block, plane, window, all);
  };
  share(PICTURE::tiles(stretch.to), [&](Whole tile) {
    const auto desk = std::make_unique_for_overwrite<Desk>();
    keep(
      tile, stretched(desk->block, stretch, tile, desk->dots, gathered)
              ? &desk->dots
              : nullptr);
    return true;
  });
}

}  // namespace

auto PHOTO::RESAMPLE::stretch(
  PICTURE::Size from, PICTURE::Size to, Reading reading, Whole levels)
  -> Stretch {
  Stretch made{
    to, 0, double(from.w) / double(to.w), double(from.h) / double(to.h),
    reading};
  if (reading == PICTURE::NEAREST) return made;
  while (made.level + 1 < levels && std::min(made.across, made.down) >= 4) {
    ++made.level;
    made.across /= 2;
    made.down /= 2;
  }
  return made;
}

auto PHOTO::RESAMPLE::sized(
  Planes from, PICTURE::Size to, Reading reading, const WORK::Share &share)
  -> PICTURE::Tiles {
  if (from.empty() || !from.front().table) return {to, nullptr};
  if (from.front().size == to) return from.front();
  Vector<PICTURE::Patch> patches(PICTURE::tiles(to));
  const Stretch how = stretch(from.front().size, to, reading, from.size());
  ::made(from, how, share, [&](Whole tile, const Dots *dots) {
    patches[tile] = {tile, dots ? RESAMPLE::tile(*dots) : nullptr};
  });
  return PICTURE::with({to, nullptr}, patches);
}

auto PHOTO::RESAMPLE::sized(
  Covers from, PICTURE::Size to, Reading reading, const WORK::Share &share)
  -> PICTURE::Cover {
  if (from.empty()) return {to, 0, nullptr};
  const PICTURE::Cover &full = from.front();
  if (!full.table || full.size == to) return {to, full.rest, full.table};
  Vector<PICTURE::Dab> dabs(PICTURE::tiles(to));
  const Stretch how = stretch(full.size, to, reading, from.size());
  ::made(from, how, share, [&](Whole tile, const Dots *dots) {
    dabs[tile] = {tile, dots ? shade(*dots) : nullptr};
  });
  return PICTURE::with(PICTURE::Cover{to, full.rest, nullptr}, dabs);
}
