// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "tools.pose.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::POSE::Held;

auto veils(const Held &held) -> Flag {
  const Picture &full = held.rest.pictures.front();
  return std::ranges::any_of(held.layers, [&](Whole number) {
    return TOOLS::POSE::veiled(full, layer(full, number));
  });
}

}  // namespace

auto PHOTO::TOOLS::POSE::held(
  const Picture &picture, const COMPOSITE::Levels &levels, const Wish &wish,
  const WORK::Share &share) -> Held {
  Held held;
  held.before = picture;
  held.taking = taking(picture, wish);
  held.copy = wish.copy && held.taking != OUTLINE;
  if (held.taking == LAYERS)
    layered(held, levels, share);
  else if (held.taking != OUTLINE)
    picked(held, share);
  else if (picture.selection)
    outlined(held, levels);
  for (const Window &box : held.boxes) held.box = joined(held.box, box);
  const Flag bare = held.box.to.x <= held.box.from.x;
  if (bare && held.taking == LAYERS && ::veils(held))
    held.box = {
      {-held.from.x, -held.from.y},
      {Integer(picture.size.w) - held.from.x,
       Integer(picture.size.h) - held.from.y}};
  held.box.from.x += held.from.x;
  held.box.from.y += held.from.y;
  held.box.to.x += held.from.x;
  held.box.to.y += held.from.y;
  return held;
}

void PHOTO::TOOLS::POSE::ready(
  Held &held, Whole level, const WORK::Share &share) {
  for (COMPOSITE::Levels *levels : {&held.rest, &held.body}) {
    const Picture full = levels->pictures.front();
    COMPOSITE::follow(*levels, full, level, share);
  }
}
