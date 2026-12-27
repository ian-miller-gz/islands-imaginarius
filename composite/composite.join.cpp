// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "composite.join.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using COMPOSITE::JOIN::Work;

auto layered(const Work &work) -> Layer {
  Layer made = STACK::blank(work.before);
  if (const Whole into = work.answer.into; into != 0) {
    made.number = into;
    made.facts.name = layer(work.before, into).facts.name;
  }
  Vector<Patch> patches;
  for (Whole tile = 0; tile < work.tiles.size(); ++tile)
    if (work.tiles[tile]) patches.push_back({tile, work.tiles[tile]});
  made.tiles = with({work.before.size, nullptr}, patches);
  made.beyond = work.beyond;
  return made;
}

auto made(const Work &work) -> Edit {
  Layer layer = ::layered(work);
  const Whole number = layer.number;
  Picture after = work.before;
  if (work.answer.way == COMPOSITE::JOIN::FLAT)
    after.layers = {std::move(layer)};
  else if (work.answer.way == COMPOSITE::JOIN::STAMP)
    after.layers.push_back(std::move(layer));
  else
    after =
      COMPOSITE::JOIN::settled(work.before, work.answer, std::move(layer));
  after.next = std::max(after.next, number + 1);
  aim(after, number, {}, BODY);
  return edit(STACKED, work.before, std::move(after), work.answer.act);
}

auto grounded(const Tile &made, Size size, Whole place) -> Tile {
  static const Tile white = tile(
    Colour{PALETTE::WHOLE, PALETTE::WHOLE, PALETTE::WHOLE, PALETTE::WHOLE});
  COMPOSITE::Stack stack{{.tile = cut(white, size, place)}};
  if (made) stack.push_back({.tile = made});
  return COMPOSITE::laid(stack, corner(size, place));
}

void laid(Work &work, Whole tile) {
  Tile made = COMPOSITE::tile(work.joined, tile);
  if (work.answer.way == COMPOSITE::JOIN::FLAT)
    made = ::grounded(made, work.before.size, tile);
  work.tiles[tile] = std::move(made);
}

}  // namespace

auto PHOTO::COMPOSITE::JOIN::begin(const Picture &picture, const Answer &answer)
  -> Work {
  const Whole all = PICTURE::tiles(picture.size);
  Work work{
    .before = picture,
    .joined = picture,
    .answer = answer,
    .tiles = Vector<Tile>(all),
    .moved = Vector<Channel>(all),
    .edit = edit(STACKED, picture, picture)};
  if (answer.way == INTO)
    work.joined = apart(picture, answer.layers, common(picture, answer.layers));
  return work;
}

auto PHOTO::COMPOSITE::JOIN::turn(Work &work, const WORK::Share &share)
  -> Flag {
  const Whole all = work.tiles.size();
  if (!share(all, [&work](Whole tile) {
        ::laid(work, tile);
        return true;
      }))
    return false;
  work.beyond = spread(work, share);
  Edit edit = ::made(work);
  std::swap(work.edit, edit);
  if (work.answer.way != INTO) return true;
  work.rebased = rebased(work);
  return share(all, [&work](Whole tile) {
    work.moved[tile] = moved(work, tile) ? 1 : 0;
    return true;
  });
}

auto PHOTO::COMPOSITE::JOIN::done(Work &work) -> Edit {
  return std::move(work.edit);
}

auto PHOTO::COMPOSITE::JOIN::altered(const Work &work) -> Flag {
  return std::ranges::contains(work.moved, Channel{1});
}
