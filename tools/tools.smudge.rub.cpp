// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.smudge.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::SMUDGE;

constexpr Float FULL = PALETTE::WHOLE;
constexpr Float DEEP = 65535.0f * FULL;

struct Part {
  Integer west = 0, east = 0, north = 0, south = 0;
};

auto shared(const Window &box, Cell corner, Size size) -> Part {
  constexpr Integer LAST = SIDE;
  return {
    std::max<Integer>(box.from.x - corner.x, 0),
    std::min({box.to.x - corner.x, LAST, Integer(size.w) - corner.x}),
    std::max<Integer>(box.from.y - corner.y, 0),
    std::min({box.to.y - corner.y, LAST, Integer(size.h) - corner.y})};
}

auto byte(Float value) -> Channel {
  const Float held = value < 0.0f ? 0.0f : value;
  return Channel((held > 1.0f ? 1.0f : held) * ::FULL + 0.5f);
}

}  // namespace

void PHOTO::TOOLS::SMUDGE::wet(const Smudge &smudge, Wet &wet, Whole tile) {
  static const Pixels clear{};
  static const Cells none{};
  const Tile held = smudge.reader(tile);
  const Pixels &from = held ? *held : clear;
  for (Whole at = 0; at < from.size(); ++at) {
    const auto [red, green, blue, alpha] = from[at];
    const Float whole = Float(alpha) / ::FULL, part = whole / ::FULL;
    wet.lanes[at] =
      Lane{Float(red) * part, Float(green) * part, Float(blue) * part, whole};
  }
  const Shade weight = PICTURE::weight(smudge.before, tile);
  wet.weight = weight ? *weight : none;
}

void PHOTO::TOOLS::SMUDGE::rub(
  Smudge &smudge, Wet &wet, const STROKE::Place &at, Whole tile) {
  const Window box = SMUDGE::box(smudge, at);
  const Cell corner = PICTURE::corner(smudge.before.size, tile);
  const auto [west, east, north, south] =
    ::shared(box, corner, smudge.before.size);
  STROKE::Plane plane{};
  press(plane, smudge.form, {at.x, at.y, at.x, at.y, 1, false}, corner);
  const Float kept = smudge.begun ? smudge.kept : 0.0f, taken = 1.0f - kept;
  for (Integer y = north; y < south; ++y) {
    Lane *carried = smudge.carried.data() +
                    (corner.y + y - box.from.y) * Integer(smudge.side) +
                    corner.x + west - box.from.x;
    for (Integer x = west; x < east; ++x, ++carried) {
      const Whole each = Whole(y) * SIDE + Whole(x);
      Lane &here = wet.lanes[each];
      *carried = kept * *carried + taken * here;
      const Float part = Float(plane[each]) * Float(wet.weight[each]) / ::DEEP;
      here += part * (*carried - here);
      wet.moved[each] += (1.0f - wet.moved[each]) * part;
    }
  }
  wet.stale = smudge.begun;
}

auto PHOTO::TOOLS::SMUDGE::dried(const Smudge &smudge, Whole tile) -> Tile {
  const Wet &wet = *smudge.wets.at(tile);
  Pixels made{};
  Cells moved{};
  for (Whole at = 0; at < made.size(); ++at) {
    const Lane &one = wet.lanes[at];
    const Float alpha = one[3], part = alpha > 0.0f ? 1.0f / alpha : 0.0f;
    moved[at] = ::byte(wet.moved[at]);
    if (::byte(alpha) == 0) continue;
    made[at] = {
      ::byte(one[0] * part), ::byte(one[1] * part), ::byte(one[2] * part),
      ::byte(alpha)};
  }
  Picture free = smudge.before;
  if (free.face != QUICK) free.selection = nullptr;
  return mixed(
    free, tile, PICTURE::tile(made), smudge.all ? shade(moved) : whole());
}
