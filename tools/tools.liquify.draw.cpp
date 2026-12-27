// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.liquify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::LIQUIFY;

constexpr Whole SIDE = PICTURE::SIDE;
constexpr Whole EVEN = 2;
static_assert(PITCH == Whole{1} << EVEN);

struct Places {
  std::array<Whole, SIDE> first{};
  std::array<Float, SIDE> part{};
};

auto places(Whole level) -> Places {
  Places made;
  for (Whole at = 0; at < SIDE; ++at) {
    const Float place =
      (Float(at) + 0.5f) * Float(Whole{1} << level) / Float(PITCH);
    made.first[at] = level > ::EVEN ? at : Whole(place);
    made.part[at] = level > ::EVEN ? 0.0f : place - Float(Whole(place));
  }
  return made;
}

auto plane(const Mesh &mesh, Whole level, PICTURE::Cell corner) -> Plane {
  const Whole step = level > ::EVEN ? Whole{1} << (level - ::EVEN) : 1;
  const Whole side = level > ::EVEN ? SIDE : (SIDE << level) / PITCH;
  const Integer pitch = PITCH, middle = Integer(step / 2);
  const auto first = [&](Integer at) {
    return (at << Integer(level)) / pitch + middle;
  };
  Plane made{
    .from = {first(corner.x), first(corner.y)},
    .step = step,
    .w = side + 1,
    .h = side + 1};
  read(mesh, made);
  return made;
}

void drawn(
  const Vector<Float> &from, Whole wide, const Places &places, Float times,
  std::array<Float, SIDE * SIDE> &to) {
  std::array<Float, SIDE + 1> row{};
  Whole at = 0;
  for (Whole y = 0; y < SIDE; ++y) {
    const Float *one = from.data() + places.first[y] * wide;
    const Float down = places.part[y];
    for (Whole x = 0; x < wide; ++x)
      row[x] = (one[x] + (one[x + wide] - one[x]) * down) * times;
    for (Whole x = 0; x < SIDE; ++x) {
      const Float west = row[places.first[x]];
      to[at++] = west + (row[places.first[x] + 1] - west) * places.part[x];
    }
  }
}

}  // namespace

void PHOTO::TOOLS::LIQUIFY::draw(
  const Mesh &mesh, Whole level, PICTURE::Cell corner, Drawn &to) {
  const Plane plane = ::plane(mesh, level, corner);
  const ::Places places = ::places(level);
  const Float times = 1.0f / Float(Whole{1} << level);
  ::drawn(plane.x, plane.w, places, times, to.x);
  ::drawn(plane.y, plane.w, places, times, to.y);
  ::drawn(plane.frozen, plane.w, places, 1.0f, to.frozen);
}
