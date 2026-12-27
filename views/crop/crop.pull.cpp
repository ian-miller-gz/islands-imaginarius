// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../views.snap.hpp"
#include "crop.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Spot;
using VIEWS::CROP::act;
using VIEWS::CROP::Crop;
using VIEWS::CROP::pull;
using VIEWS::CROP::Stand;
namespace CROPS = TOOLS::CROP;
namespace HANDS = TOOLS::HANDLES;

constexpr double SHORT = 8;

auto caught(Whole region, Spot at, SNAP::Ways ways = SNAP::BOTH) -> Spot {
  return VIEWS::CROP::spot(
    SNAP::at(region, {Float(at.x), Float(at.y)}, {}, ways));
}

auto reached(const PRESS::Pull &press) -> Spot {
  const Spot from = VIEWS::CROP::spot(press.from),
             to = VIEWS::CROP::spot(press.to);
  const Stand &start = pull().from;
  if (start.crop.angle != 0 || start.seat != start.crop.middle) return to;
  const auto corners = CROPS::box(start.crop).corners;
  const Spot one = corners[pull().part / 2 % 4];
  const Spot other = corners[(pull().part + 1) / 2 % 4];
  const Spot now{
    (one.x + other.x) / 2 + to.x - from.x,
    (one.y + other.y) / 2 + to.y - from.y};
  const auto [x, y] = ::caught(press.region, now, SNAP::ways(pull().part));
  return {to.x + x - now.x, to.y + y - now.y};
}

auto drawn(const PRESS::Pull &press, double ratio) -> Crop {
  Spot from = ::caught(press.region, VIEWS::CROP::spot(press.from));
  const Spot to = ::caught(press.region, VIEWS::CROP::spot(press.to));
  if (press.now.alt) from = {2 * from.x - to.x, 2 * from.y - to.y};
  if (ratio <= 0 && press.now.shift) ratio = 1;
  return CROPS::drawn(from, to, ratio);
}

}  // namespace

auto PHOTO::VIEWS::CROP::spot(VIEWPORT::Point at) -> Spot {
  return {double(at.x), double(at.y)};
}

auto PHOTO::VIEWS::CROP::made(const PRESS::Pull &press) -> Stand {
  const Stand &start = pull().from;
  const double held = ratio(start.shape, act().size);
  if (pull().draws) return followed(start, CROPS::even(::drawn(press, held)));
  const HANDS::Part part = pull().part;
  const HANDS::Chord chord{false, press.now.shift, press.now.alt};
  const Spot from = spot(press.from), to = spot(press.to);
  Crop box = seen(start);
  if (part == HANDS::OUTSIDE) {
    box.angle = start.crop.angle;
    box = CROPS::pulled(box, part, to, from, 0, chord);
    return followed(start, CROPS::leaned(start.crop, box.angle, act().size));
  }
  if (part == HANDS::INSIDE) {
    const Spot at = CROPS::pulled(box, part, from, to, 0, chord).middle;
    const Spot by{at.x - box.middle.x, at.y - box.middle.y};
    return {CROPS::slid(start.crop, by, act().size), start.shape, start.seat};
  }
  box = CROPS::pulled(box, part, from, ::reached(press), held, chord);
  box.middle = CROPS::beneath(lie(start), box.middle);
  box.angle = start.crop.angle;
  return followed(start, CROPS::even(box));
}

auto PHOTO::VIEWS::CROP::levelled(const PRESS::Pull &press) -> Stand {
  const Spot from = spot(press.from), to = spot(press.to);
  if (std::hypot(to.x - from.x, to.y - from.y) < ::SHORT * pull().unit)
    return pull().from;
  const CROPS::Lie under = lie(pull().from);
  const double angle =
    CROPS::straightened(CROPS::beneath(under, from), CROPS::beneath(under, to));
  return followed(
    pull().from, CROPS::leaned(pull().from.crop, angle, act().size));
}
