// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <atomic>
#include <cmath>

#include "tools.liquify.dab.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::LIQUIFY;

constexpr Integer REACH = 3;

std::atomic<Whole> numbered{0};

auto weights(const Tip &tip) -> Weights {
  const Float bend = std::exp2(2.0f - tip.density / 50.0f);
  Weights made;
  for (Whole at = 0; at <= 256; ++at)
    made.table[at] =
      tip.pressure / 100.0f * std::pow(1.0f - Float(at) / 256.0f, bend);
  return made;
}

auto farthest(const Tip &tip, const Dab &dab) -> Float {
  const Float turned = tip.size / 2.0f * std::min(dab.turn, 2.0f);
  return std::max(turned, std::hypot(dab.by.x, dab.by.y));
}

auto met(const Mesh &mesh, const Tip &tip, const Dab &dab) -> PICTURE::Window {
  const auto knot = [&](Float at, Whole knots) {
    const Float place = std::floor(at / Float(PICTURE::SIDE));
    return std::clamp<Integer>(Integer(place), 0, Integer(knots));
  };
  const Whole wide = across(mesh), deep = mesh.knots.size() / wide;
  const Float radius = tip.size / 2.0f;
  return {
    {knot(dab.at.x - radius, wide), knot(dab.at.y - radius, deep)},
    {knot(dab.at.x + radius + PICTURE::SIDE, wide),
     knot(dab.at.y + radius + PICTURE::SIDE, deep)}};
}

auto plane(const Mesh &mesh, const PICTURE::Window &knots, Float farthest)
  -> Plane {
  constexpr Integer SIDE = KNOTS;
  const Integer more = Integer(farthest / Float(PITCH)) + ::REACH;
  Plane made{
    .from = {knots.from.x * SIDE - more, knots.from.y * SIDE - more},
    .w = Whole((knots.to.x - knots.from.x) * SIDE + 2 * more),
    .h = Whole((knots.to.y - knots.from.y) * SIDE + 2 * more)};
  read(mesh, made);
  return made;
}

auto laid(const Work &work, PICTURE::Cell knot, const Knot &old) -> Knot {
  constexpr Integer SIDE = KNOTS;
  const auto made =
    old ? std::make_shared<Nodes>(*old) : std::make_shared<Nodes>();
  if (!moved(work, {knot.x * SIDE, knot.y * SIDE}, *made)) return old;
  const auto rests = [](const auto &one) {
    return std::ranges::all_of(one, [](Float at) { return at == 0.0f; });
  };
  if (rests(made->x) && rests(made->y) && rests(made->frozen)) return nullptr;
  made->number = ++::numbered;
  return made;
}

}  // namespace

void PHOTO::TOOLS::LIQUIFY::lay(
  Mesh &mesh, const Tip &tip, const Dab &dab, const WORK::Share &share) {
  const auto [from, to] = ::met(mesh, tip, dab);
  if (from.x >= to.x || from.y >= to.y) return;
  const Work work{
    tip, dab, ::weights(tip),
    ::plane(mesh, {from, to}, ::farthest(tip, dab))};
  const Whole wide = Whole(to.x - from.x), row = across(mesh);
  share(wide * Whole(to.y - from.y), [&](Whole part) {
    const PICTURE::Cell knot = {
      from.x + Integer(part % wide), from.y + Integer(part / wide)};
    Knot &one = mesh.knots[Whole(knot.y) * row + Whole(knot.x)];
    one = ::laid(work, knot, one);
    return true;
  });
}
