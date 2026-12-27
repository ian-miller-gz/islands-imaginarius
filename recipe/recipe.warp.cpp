// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.swept.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace {
using namespace PHOTO;
using RECIPE::Field;
using RECIPE::Lane;
using RECIPE::Reader;
using RECIPE::Spot;
using RECIPE::Warp;

constexpr Float SHRUNK = 1.5f;

auto apart(Spot one, Spot other) -> Float {
  return std::max(std::fabs(one.x - other.x), std::fabs(one.y - other.y));
}

auto sampled(Reader &from, Spot source, Float shrunk) -> Lane {
  if (shrunk < ::SHRUNK) return RECIPE::cubic(from, source.x, source.y);
  const Whole coarser = Whole(std::lround(std::log2(shrunk)));
  return RECIPE::linear(
    from, std::min(coarser, RECIPE::COARSEST), source.x, source.y);
}

void row(const Warp &warp, Spot from, Vector<Spot> &to) {
  for (Whole at = 0; at < to.size(); ++at)
    to[at] = warp({from.x + Float(at), from.y});
}

void tile(
  Reader &from, const Warp &warp, const PICTURE::Window &all, Field &to) {
  const Whole wide = Whole(all.to.x - all.from.x);
  const Whole pitch = Whole(to.window.to.x - to.window.from.x);
  const Float left = Float(all.from.x) + 0.5f;
  Vector<Spot> here(wide + 1), below(wide + 1);
  ::row(warp, {left, Float(all.from.y) + 0.5f}, below);
  for (Integer y = all.from.y; y < all.to.y; ++y) {
    std::swap(here, below);
    ::row(warp, {left, Float(y) + 1.5f}, below);
    const Whole first = Whole(y - to.window.from.y) * pitch +
                        Whole(all.from.x - to.window.from.x);
    for (Whole at = 0; at < wide; ++at) {
      const Spot own{left + Float(at), Float(y) + 0.5f};
      const Float shrunk =
        std::max(::apart(here[at], here[at + 1]), ::apart(here[at], below[at]));
      RECIPE::put(
        to, first + at,
        here[at] == own ? RECIPE::pixel(from, all.from.x + Integer(at), y)
                        : ::sampled(from, here[at], shrunk));
    }
  }
}

void laid(Reader &from, const Warp &warp, Field &to) {
  constexpr Integer SIDE = PICTURE::SIDE;
  const auto &[first, last] = to.window;
  for (Integer y = first.y; y < last.y; y += SIDE)
    for (Integer x = first.x; x < last.x; x += SIDE)
      ::tile(
        from, warp,
        {{x, y}, {std::min(x + SIDE, last.x), std::min(y + SIDE, last.y)}}, to);
}

}  // namespace

auto PHOTO::RECIPE::pixel(Reader &from, Integer x, Integer y) -> Lane {
  return nearest(from, Float(x) + 0.5f, Float(y) + 0.5f);
}

void PHOTO::RECIPE::filled(
  Field &to, const std::function<Lane(Integer x, Integer y)> &act) {
  swept(to, act);
}

auto PHOTO::RECIPE::warped(Warp warp) -> Gather {
  return [warp = std::move(warp)](Reader &from, Field &to) {
    ::laid(from, warp, to);
  };
}
