// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.snap.hpp"
#include "shape.grip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace HANDS = TOOLS::HANDLES;
namespace RESHAPE = SHAPE::RESHAPE;

auto spot(PATH::Point at) -> HANDS::Spot { return {at.x, at.y}; }

auto seat(const HANDS::Box &box, HANDS::Part part) -> PATH::Point {
  const HANDS::Spot &one = box.corners[part / 2 % 4];
  const HANDS::Spot &other = box.corners[(part + 1) / 2 % 4];
  return {(one.x + other.x) / 2, (one.y + other.y) / 2};
}

auto caught(
  const SHAPE::Handle &now, const PRESS::Pull &pull, PATH::Point from,
  SNAP::Ways ways = SNAP::BOTH) -> PATH::Point {
  const VIEWPORT::Point at = SNAP::at(
    pull.region,
    {Float(from.x) + pull.to.x - pull.from.x,
     Float(from.y) + pull.to.y - pull.from.y},
    {now.layer}, ways);
  return {double(at.x), double(at.y)};
}

auto boxed(const SHAPE::Handle &now, const PRESS::Pull &pull)
  -> PICTURE::Rule {
  const HANDS::Box box = RESHAPE::box(*now.start);
  const HANDS::Part part = now.grip.part;
  const PATH::Point from = ::seat(box, part);
  const PATH::Point to = ::caught(now, pull, from, SNAP::ways(part));
  return RESHAPE::sized(
    now.start, HANDS::pulled(
                 box, part, HANDS::SCALE, ::spot(from), ::spot(to),
                 {.shift = !pull.now.shift, .alt = pull.now.alt}));
}

auto leaned(const SHAPE::Handle &now, const PRESS::Pull &pull)
  -> PICTURE::Rule {
  return RESHAPE::leaned(
    now.start,
    HANDS::pulled(
      RESHAPE::box(*now.start), HANDS::OUTSIDE, HANDS::ROTATE,
      {double(pull.from.x), double(pull.from.y)},
      {double(pull.to.x), double(pull.to.y)}, {.shift = pull.now.shift}));
}

}  // namespace

auto PHOTO::VIEWS::SHAPE::reshaped(const Handle &now, const PRESS::Pull &pull)
  -> PICTURE::Rule {
  const RESHAPE::Hold hold = now.grip.hold;
  if (hold == RESHAPE::BOX) return ::boxed(now, pull);
  if (hold == RESHAPE::TURN) return ::leaned(now, pull);
  if (hold == RESHAPE::ROUND)
    return RESHAPE::rounded(
      now.start, {double(pull.to.x) - double(pull.from.x),
                  double(pull.to.y) - double(pull.from.y)});
  return RESHAPE::ended(
    now.start, hold, ::caught(now, pull, RESHAPE::end(*now.start, hold)),
    pull.now.shift);
}
