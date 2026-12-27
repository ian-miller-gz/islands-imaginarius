// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <mutex>

#include "tools.modify.hpp"
#include "tools.quick.internal.hpp"
#include "tools.wand.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::QUICK;

constexpr Float TIP = 12;
constexpr Float LEAST = 7;
constexpr Float LONG = 1.5f;
constexpr Float EVEN = 2;

auto once(Reader read, Whole tiles) -> Reader {
  struct Held {
    std::once_flag made;
    Tile tile;
  };
  const auto held = std::make_shared<std::vector<Held>>(tiles);
  return [held, read = std::move(read)](Whole tile) {
    Held &one = (*held)[tile];
    std::call_once(one.made, [&] { one.tile = read(tile); });
    return one.tile;
  };
}

auto reader(const Picture &picture, Flag shown) -> Reader {
  return ::once(
    TOOLS::WAND::reader(picture, shown), PICTURE::tiles(picture.size));
}

auto masked(const Field &field, Size size) -> Mask {
  Mask mask{size, {}};
  const auto &[from, to] = field.window;
  for (const Whole tile : met(size, field.window)) {
    const Cell at = corner(size, tile);
    Rows rows{};
    for (Integer place = 0; place < Integer(SIDE * SIDE); ++place) {
      const Integer over = place % Integer(SIDE), down = place / Integer(SIDE);
      const Integer x = at.x + over, y = at.y + down;
      if (x < from.x || y < from.y || x >= to.x || y >= to.y) continue;
      const Whole cell = Whole(y - from.y) * field.wide + Whole(x - from.x);
      rows[Whole(down)] |= Row(field.found[cell]) << Whole(over);
    }
    put(mask, tile, rows);
  }
  return mask;
}

auto length(const Stroke &stroke) -> Float {
  const auto [west, east] = std::ranges::minmax(stroke.spots, {}, &Spot::x);
  const auto [north, south] = std::ranges::minmax(stroke.spots, {}, &Spot::y);
  return Float(std::max(east.x - west.x, south.y - north.y)) + stroke.size;
}

}  // namespace

auto PHOTO::TOOLS::QUICK::level(const Stroke &stroke, Size size) -> Whole {
  const Float past = Float(std::max(size.w, size.h)) / Float(LONGEST);
  const Float most = std::max(
    {stroke.size / ::TIP, ::length(stroke) * ::LONG / Float(LONGEST),
     std::min(past, stroke.size / ::LEAST)});
  Whole made = 0;
  while (made < COMPOSITE::HALVES && Float(2 << made) <= most) ++made;
  return made;
}

auto PHOTO::TOOLS::QUICK::grown(
  const COMPOSITE::Levels &levels, const Selection &standing,
  const Stroke &stroke, Flag shown, const WORK::Share &share) -> Cover {
  const auto &pictures = levels.pictures;
  Whole at = level(stroke, pictures.front().size);
  const Size size = pictures[at].size;
  Field made = field(stroke, at, size, standing, share);
  if (!read(made, ::reader(pictures[at], shown), size, share))
    return {pictures.front().size};
  calm(made);
  weigh(made, stroke.taken);
  grow(made, stroke.taken);
  part(made);
  mend(made);
  Mask mask = ::masked(made, size);
  while (at-- > 0)
    mask =
      refined(mask, pictures[at].size, ::reader(pictures[at], shown), share);
  return MODIFY::modified(cover(mask), MODIFY::SMOOTH, ::EVEN, share);
}
