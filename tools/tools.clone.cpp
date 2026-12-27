// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.clone.hpp"

#include <algorithm>
#include <memory>
#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Integer STEP = SIDE;

void copied(Pixels &made, const Pixels &held, Cell lies, Cell from, Size size) {
  const Integer west = std::max(lies.x, from.x);
  const Integer east =
    std::min(std::min(lies.x, from.x) + ::STEP, Integer(size.w));
  const Integer north = std::max(lies.y, from.y);
  const Integer south =
    std::min(std::min(lies.y, from.y) + ::STEP, Integer(size.h));
  if (east <= west) return;
  for (Integer y = north; y < south; ++y)
    std::copy_n(
      held.begin() + (y - lies.y) * ::STEP + west - lies.x, east - west,
      made.begin() + (y - from.y) * ::STEP + west - from.x);
}

}  // namespace

auto PHOTO::TOOLS::CLONE::reader(Picture picture, Sample sample)
  -> SEARCH::Reader {
  if (sample == CURRENT || picture.face != BODY)
    return [picture = std::move(picture)](Whole tile) {
      return target(picture, tile);
    };
  COMPOSITE::Run run;
  if (sample == BELOW) run.count = place(picture, picture.aimed) + 1;
  return [picture = std::move(picture), run](Whole tile) {
    return COMPOSITE::tile(picture, tile, run);
  };
}

auto PHOTO::TOOLS::CLONE::displaced(const From &from, Cell corner) -> Tile {
  const Cell at = {corner.x + from.by.x, corner.y + from.by.y};
  const Window window{at, {at.x + ::STEP, at.y + ::STEP}};
  std::shared_ptr<Pixels> made;
  for (const Whole tile : met(from.size, window)) {
    const Tile held = from.reader(tile);
    if (!held) continue;
    if (!made) made = std::make_shared<Pixels>();
    ::copied(*made, *held, PICTURE::corner(from.size, tile), at, from.size);
  }
  return made;
}

auto PHOTO::TOOLS::CLONE::source(From from, Size size) -> Source {
  return [from = std::move(from), size](Whole tile, const Tile &) {
    return displaced(from, corner(size, tile));
  };
}
