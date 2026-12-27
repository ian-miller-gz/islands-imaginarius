// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "bake.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::BAKE;

auto adjusted(const Work &work, Whole tile) -> Tile {
  const Tile held = target(work.before, tile);
  if (!held || !work.want.rule->point) return held;
  const COMPOSITE::Stack stack = {
    {.tile = held},
    {.act = COMPOSITE::ADJUST,
     .blend = work.want.blend,
     .weight = Float(work.want.opacity) / Float(PALETTE::WHOLE),
     .rule = work.want.rule}};
  return COMPOSITE::laid(stack, corner(work.before.size, tile));
}

auto same(const Tile &one, const Tile &other) -> Flag {
  return one == other || (one && other && *one == *other);
}

auto made(const Work &work, const Block &block) -> Vector<Patch> {
  if (work.kernel || work.gather) return spread(work, block);
  Vector<Patch> made;
  const Flag faded = !work.want.rule && work.want.under;
  if (!faded && !work.want.rule) return made;
  for (const Whole tile : block.tiles)
    made.push_back(
      {tile, faded ? BAKE::faded(work, tile) : ::adjusted(work, tile)});
  return made;
}

auto old(const Work &work, Whole tile) -> Tile {
  if (!work.want.kept) return target(work.before, tile);
  return at(layer(work.before, work.before.aimed).tiles, tile);
}

}  // namespace

auto PHOTO::BAKE::begin(
  const Picture &picture, const Want &want, const Window *view)
  -> std::shared_ptr<Work> {
  auto work = std::make_shared<Work>();
  work->before = picture;
  work->want = want;
  const Window whole = window(picture.size);
  const Flag chosen = picture.selection && picture.face != QUICK;
  work->place = {
    picture.size, chosen ? box(*picture.selection) : whole, picture.level};
  if (want.rule) work->row = RECIPE::row(want.rule->name);
  if (work->row != nullptr && work->row->kernel != nullptr)
    work->kernel = work->row->kernel(*want.rule, work->place);
  if (work->row != nullptr && work->row->gather != nullptr)
    work->gather = work->row->gather(*want.rule, work->place);
  if (want.gather) work->gather = want.gather;
  if (want.gather && view == nullptr) view = &want.part;
  work->blocks = blocks(*work, view);
  work->made.resize(work->blocks.size());
  if (view == nullptr) work->outer = outer(*work);
  return work;
}

auto PHOTO::BAKE::parts(const Work &work) -> Whole {
  return work.blocks.size() + (work.outer ? parts(*work.outer) : 0);
}

auto PHOTO::BAKE::turn(Work &work, Whole part) -> Flag {
  if (part >= work.blocks.size())
    return turn(*work.outer, part - work.blocks.size());
  Vector<Patch> &patches = work.made[part];
  patches = ::made(work, work.blocks[part]);
  if (!work.want.kept && !work.want.under)
    for (auto &[tile, laid] : patches)
      laid = mixed(work.before, tile, laid, whole());
  std::erase_if(patches, [&work](const Patch &patch) {
    return ::same(patch.laid, ::old(work, patch.tile));
  });
  return true;
}
