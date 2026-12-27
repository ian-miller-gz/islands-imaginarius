// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.blur.hpp"

namespace {
using namespace PHOTO;
using RECIPE::BLUR::Plane;

struct Between {
  Whole first = 0, second = 0;
  Float part = 0;
};
using Line = Vector<Between>;

struct Side {
  Integer from = 0;
  Whole room = 0;
};

auto line(const Side &from, Whole times, const Side &to) -> Line {
  const Float shrunk = 1.0f / Float(Whole{1} << times);
  const auto held = [&](Integer at) {
    return Whole(
      std::clamp<Integer>(at - from.from, 0, Integer(from.room) - 1));
  };
  Line made(to.room);
  for (Whole at = 0; at < to.room; ++at) {
    const Float place = (Float(to.from + Integer(at)) + 0.5f) * shrunk - 0.5f;
    const Float low = std::floor(place);
    made[at] = {held(Integer(low)), held(Integer(low) + 1), place - low};
  }
  return made;
}

void lay(
  const Vector<Float> &from, Whole wide, const Line &across, const Line &down,
  Vector<Float> &to) {
  Vector<Float> mixed(wide);
  for (Whole y = 0; y < down.size(); ++y) {
    const Float *north = from.data() + down[y].first * wide;
    const Float *south = from.data() + down[y].second * wide;
    const Float part = down[y].part;
    for (Whole x = 0; x < wide; ++x)
      mixed[x] = north[x] + (south[x] - north[x]) * part;
    Float *row = to.data() + y * across.size();
    for (Whole x = 0; x < across.size(); ++x) {
      const Between &at = across[x];
      const Float west = mixed[at.first], east = mixed[at.second];
      row[x] = west + (east - west) * at.part;
    }
  }
}

}  // namespace

void PHOTO::RECIPE::BLUR::enlarged(const Plane &from, Whole times, Plane &to) {
  const Line across = ::line({-1, from.w}, times, {0, to.w});
  const Line down = ::line({-1, from.h}, times, {0, to.h});
  ::lay(from.cells, from.w, across, down, to.cells);
}

void PHOTO::RECIPE::BLUR::enlarged(const Field &from, Whole times, Field &to) {
  const auto [left, right] = from.window;
  const auto [first, last] = to.window;
  const Side wide{left.x, Whole(right.x - left.x)};
  const Side deep{left.y, Whole(right.y - left.y)};
  const Line across = ::line(wide, times, {first.x, Whole(last.x - first.x)});
  const Line down = ::line(deep, times, {first.y, Whole(last.y - first.y)});
  ::lay(from.red, wide.room, across, down, to.red);
  ::lay(from.green, wide.room, across, down, to.green);
  ::lay(from.blue, wide.room, across, down, to.blue);
  ::lay(from.alpha, wide.room, across, down, to.alpha);
}
