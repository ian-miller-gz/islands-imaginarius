// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <string_view>

#include "../../disk.hpp"
#include "../../session.hpp"
#include "polygon.hpp"
#include "polygon.sides.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Spot;
using POLYGON::act;
using PRESS::Pull;

constexpr Float TWICE = 0.35f;
constexpr double APART = 4.0;
constexpr double SNAPS = 6.0;

auto handed(const Pull &) -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == POLYGON::NAME;
}

auto standing(const Pull &pull) -> Flag {
  return ::handed(pull) && act().document == pull.document;
}

void turned(const Pull &pull) {
  POLYGON::press(pull);
  static_cast<void>(PRESS::drop());
}

void begun(const Pull &pull, Spot at) {
  static_cast<void>(POLYGON::drop());
  act() = {
    .document = pull.document,
    .join = SELECTION::join(pull),
    .corners = {at},
    .hand = at,
    .last = DISK::GET::clock()};
}

auto twice(const Pull &pull, Spot at) -> Flag {
  const POLYGON::Act &now = act();
  return DISK::GET::clock() - now.last < ::TWICE &&
         POLYGON::beside(pull.region, at, now.corners.back(), ::APART);
}

const Flag filed = PRESS::offer(
                     {.name = "polygon.on",
                      .rank = PRESS::FRAME,
                      .wants = ::standing,
                      .turn = ::turned}) &&
                   PRESS::offer(
                     {.name = POLYGON::NAME,
                      .rank = PRESS::TOOL,
                      .wants = ::handed,
                      .turn = ::turned});

}  // namespace

auto PHOTO::VIEWS::POLYGON::beside(
  Whole region, Spot at, Spot corner, double units) -> Flag {
  return std::hypot(at.x - corner.x, at.y - corner.y) <=
         units * HANDLES::unit(region);
}

auto PHOTO::VIEWS::POLYGON::closes(Whole region, Spot at) -> Flag {
  const Vector<Spot> &corners = act().corners;
  return corners.size() >= LEAST &&
         beside(region, at, corners.front(), ::SNAPS);
}

void PHOTO::VIEWS::POLYGON::press(const Pull &pull) {
  const Spot at{double(pull.from.x), double(pull.from.y)};
  Act &now = act();
  if (now.document != pull.document) return ::begun(pull, crossing(at));
  if (now.closed) return;
  if (closes(pull.region, at) || ::twice(pull, at)) return close();
  Spot corner = crossing(at);
  if (pull.shift) corner = straight(now.corners.back(), corner);
  if (corner != now.corners.back()) now.corners.push_back(corner);
  now.spare.clear();
  now.hand = corner;
  now.last = DISK::GET::clock();
}
