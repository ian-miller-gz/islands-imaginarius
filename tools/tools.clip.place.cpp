// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.clip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto empty(const Window &window) -> Flag {
  return window.from.x >= window.to.x || window.from.y >= window.to.y;
}

auto holds(const Window &whole, const Window &part) -> Flag {
  return part.from.x >= whole.from.x && part.from.y >= whole.from.y &&
         part.to.x <= whole.to.x && part.to.y <= whole.to.y;
}

auto meets(const Window &one, const Window &other) -> Flag {
  return one.from.x < other.to.x && other.from.x < one.to.x &&
         one.from.y < other.to.y && other.from.y < one.to.y;
}

}  // namespace

auto PHOTO::TOOLS::CLIP::placed(
  const Clip &clip, Size picture, const Window &seen) -> Cell {
  const Integer w = Integer(clip.size.w), h = Integer(clip.size.h);
  const Window whole = window(picture);
  const auto &[from, to] = ::empty(seen) ? whole : seen;
  const Window old{clip.from, {clip.from.x + w, clip.from.y + h}};
  const Flag home = clip.whole || ::holds(whole, old);
  if (home && ::meets(old, {from, to})) return clip.from;
  return centred(clip, {from, to});
}

auto PHOTO::TOOLS::CLIP::centred(const Clip &clip, const Window &box) -> Cell {
  return {
    floored(box.from.x + box.to.x - Integer(clip.size.w), 2),
    floored(box.from.y + box.to.y - Integer(clip.size.h), 2)};
}

auto PHOTO::TOOLS::CLIP::piece(const Clip &clip, Cell at) -> Piece {
  return {
    .tiles = clip.tiles,
    .mask = clip.mask,
    .x = 2 * at.x + Integer(clip.size.w),
    .y = 2 * at.y + Integer(clip.size.h)};
}
