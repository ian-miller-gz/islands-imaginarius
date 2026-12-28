// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.smudge.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::SMUDGE;
namespace STROKE = TOOLS::STROKE;

auto within(const Window &box, Size size) -> Flag {
  return box.from.x >= 0 && box.from.y >= 0 && box.to.x <= Wide(size.w) &&
         box.to.y <= Wide(size.h);
}

void edged(Smudge &smudge, const Window &box) {
  const Size size = smudge.before.size;
  const Wide wide = Wide(size.w), deep = Wide(size.h);
  const Float kept = smudge.begun ? smudge.kept : 0.0f;
  Lane *carried = smudge.carried.data();
  for (Wide y = box.from.y; y < box.to.y; ++y)
    for (Wide x = box.from.x; x < box.to.x; ++x, ++carried) {
      if (x >= 0 && y >= 0 && x < wide && y < deep) continue;
      const Whole over = Whole(std::clamp<Wide>(x, 0, wide - 1));
      const Whole down = Whole(std::clamp<Wide>(y, 0, deep - 1));
      const Whole tile = down / SIDE * across(size) + over / SIDE;
      const Lane &here =
        smudge.wets.at(tile)->lanes[down % SIDE * SIDE + over % SIDE];
      *carried = kept * *carried + (1.0f - kept) * here;
    }
}

auto wetted(Smudge &smudge, const Window &box, const WORK::Share &share)
  -> Vector<Whole> {
  Vector<Whole> tiles = met(smudge.before.size, box), fresh;
  for (const Whole tile : tiles)
    if (auto &wet = smudge.wets[tile]; wet == nullptr) {
      wet = std::make_unique<Wet>();
      fresh.push_back(tile);
    }
  static_cast<void>(share(fresh.size(), [&](Whole part) {
    wet(smudge, *smudge.wets.at(fresh[part]), fresh[part]);
    return true;
  }));
  return tiles;
}

}  // namespace

auto PHOTO::TOOLS::SMUDGE::box(const Smudge &smudge, const STROKE::Place &at)
  -> Window {
  const Float half = Float(smudge.side) / 2.0f;
  const Wide side = Wide(smudge.side);
  const Wide x = Wide(std::floor(at.x - half + 0.5f));
  const Wide y = Wide(std::floor(at.y - half + 0.5f));
  return {{x, y}, {x + side, y + side}};
}

void PHOTO::TOOLS::SMUDGE::dab(
  Smudge &smudge, const STROKE::Place &at, const WORK::Share &share) {
  const Window box = SMUDGE::box(smudge, at);
  const Vector<Whole> tiles = ::wetted(smudge, box, share);
  if (tiles.empty()) return;
  if (!::within(box, smudge.before.size)) ::edged(smudge, box);
  static_cast<void>(share(tiles.size(), [&](Whole part) {
    rub(smudge, *smudge.wets.at(tiles[part]), at, tiles[part]);
    return true;
  }));
  smudge.begun = true;
}
