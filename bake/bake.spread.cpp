// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "bake.internal.hpp"
#include "bake.source.hpp"

using namespace PHOTO;
using namespace PHOTO::PICTURE;
using RECIPE::Field;

auto PHOTO::BAKE::over(
  const Work &work, Whole tile, const Tile &under, const Tile &top, Flag atop)
  -> Tile {
  const Whole part = work.want.opacity;
  if (!top || part == 0) return under;
  COMPOSITE::Stack stack;
  if (under) stack.push_back({.tile = under});
  stack.push_back(
    {.tile = top,
     .blend = work.want.blend,
     .weight = Float(part) / PALETTE::WHOLE,
     .atop = atop});
  return COMPOSITE::laid(stack, corner(work.before.size, tile));
}

namespace {

auto moved(const Window &window, Cell by) -> Window {
  return {
    {window.from.x + by.x, window.from.y + by.y},
    {window.to.x + by.x, window.to.y + by.y}};
}

void run(const BAKE::Work &work, Field &to) {
  const Size size = work.before.size;
  const RECIPE::Place wide{size, window(size), work.before.level};
  const Flag own = work.place.size == size;
  RECIPE::Reader from = BAKE::reader(work.before, own ? work.place : wide);
  if (work.gather) return work.gather(from, to);
  if (work.row->use == RECIPE::MAKE) return work.kernel(Field{}, to);
  const auto need = work.row->need;
  const Window made = to.window;
  to.window = ::moved(made, work.from);
  const Window read =
    need == nullptr ? to.window : need(*work.want.rule, to.window, work.place);
  Field given;
  RECIPE::read(from, 0, ::moved(read, {-work.from.x, -work.from.y}), given);
  given.window = read;
  work.kernel(given, to);
  to.window = made;
}

}  // namespace

auto PHOTO::BAKE::spread(const Work &work, const Block &block)
  -> Vector<Patch> {
  Field to = empty(block.window, work.before.level);
  ::run(work, to);
  const Flag laid =
    work.row != nullptr && !work.want.kept && work.row->use == RECIPE::MAKE;
  Vector<Patch> made;
  for (const Whole tile : block.tiles) {
    Tile one = BAKE::tile(to, corner(work.before.size, tile));
    if (laid) one = over(work, tile, target(work.before, tile), one, false);
    made.push_back({tile, cut(one, work.before.size, tile)});
  }
  return made;
}
