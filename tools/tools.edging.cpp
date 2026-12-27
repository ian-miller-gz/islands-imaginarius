// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.edging.hpp"

#include <algorithm>
#include <utility>

#include "tools.edging.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::EDGING;

struct Round {
  Reach reach;
  Flag cut = false;
  TOOLS::Manner manner = TOOLS::OVER;
};

auto laid(
  const Picture &picture, const Cover &shape, const Look &look,
  const Round &round, const WORK::Share &share) -> Picture {
  const Vector<Block> all = blocks(shape, round.reach);
  const TOOLS::Paint paint{
    TOOLS::plain(look.colour), round.manner, look.blend, look.opacity};
  Vector<Vector<Patch>> made(all.size());
  share(all.size(), [&](Whole at) {
    const Vector<Shade> by = covers(shape, all[at], round.reach, round.cut);
    for (Whole one = 0; one < by.size(); ++one) {
      const Whole tile = all[at].tiles[one];
      if (by[one])
        made[at].push_back(
          {tile, TOOLS::painted(picture, paint, tile, by[one])});
    }
    return true;
  });
  Vector<Patch> patches;
  for (const Vector<Patch> &some : made)
    patches.insert(patches.end(), some.begin(), some.end());
  std::ranges::sort(patches, {}, &Patch::tile);
  return put(picture, patches);
}

auto alongside(
  const Picture &picture, const Cover &shape, const Look &look,
  const WORK::Share &share) -> Picture {
  const auto [out, in] = reach(look);
  Picture after = picture;
  Facts &facts = after.layers[place(after, after.aimed)].facts;
  const Flag clear = std::exchange(facts.clear, true);
  if (in > 0.0f) after = ::laid(after, shape, look, {{0, in}}, share);
  after.layers[place(after, after.aimed)].facts.clear = clear;
  if (out <= 0.0f) return after;
  return ::laid(after, shape, look, {{out, 0}, false, TOOLS::BEHIND}, share);
}

}  // namespace

auto PHOTO::TOOLS::EDGING::reach(const Look &look) -> Reach {
  if (look.side == CENTRE) return {look.width / 2.0f, look.width / 2.0f};
  return look.side == INSIDE ? Reach{0, look.width} : Reach{look.width, 0};
}

auto PHOTO::TOOLS::EDGING::shape(const Picture &picture) -> Cover {
  if (picture.selection) return *picture.selection;
  Vector<Dab> dabs;
  for (Whole tile = 0; tile < tiles(picture.size); ++tile)
    if (Shade by = alpha(target(picture, tile))) dabs.push_back({tile, by});
  return with(Cover{.size = picture.size}, dabs);
}

auto PHOTO::TOOLS::EDGING::cost(const Cover &shape, const Look &look) -> Whole {
  const Reach far = reach(look);
  Whole cells = 0;
  for (const auto &[window, tiles] : blocks(shape, far))
    for (const Float by : {far.out, far.in}) {
      const Whole side = Whole(window.to.x - window.from.x) + 2 * rim(by);
      cells += side * side;
    }
  return cells;
}

auto PHOTO::TOOLS::EDGING::stroked(
  const Picture &picture, const Cover &shape, const Look &look,
  const WORK::Share &share) -> Picture {
  if (!picture.selection) return ::alongside(picture, shape, look, share);
  Picture bare = picture;
  bare.selection = nullptr;
  Picture after = ::laid(bare, shape, look, {reach(look), true}, share);
  after.selection = picture.selection;
  return after;
}
