// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.edge.internal.hpp"
#include "recipe.halo.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using EDGE::Plane;
using EDGE::Soft;

struct Lengths {
  Whole times = 0;
  Float side = 1, grown = 0;
  Vector<Float> weights;
  Whole brush = 0, blur = 0;

  explicit Lengths(const Soft &soft)
      : times(BLUR::times(soft.sigma)),
        side(Float(Whole{1} << times)),
        grown(soft.grown / side),
        weights(BLUR::weights(BLUR::left(soft.sigma, times))),
        brush(soft.grown > EDGE::LEAST ? Whole(std::ceil(grown)) + 1 : 0),
        blur(weights.size() - 1) {}
};

}  // namespace

auto PHOTO::RECIPE::EDGE::WIDE::reach(const Soft &soft) -> Whole {
  const ::Lengths lengths(soft);
  return (lengths.brush + lengths.blur + 2) << lengths.times;
}

auto PHOTO::RECIPE::EDGE::WIDE::soft(
  const Shape &shape, const PICTURE::Window &window, const Soft &soft)
  -> Plane {
  const ::Lengths lengths(soft);
  const PICTURE::Window near = met(window, soft, lengths.side);
  const PICTURE::Window read =
    RECIPE::grown(near, lengths.brush + lengths.blur);
  const Integer side = Integer{1} << lengths.times;
  const std::optional<Float> all = even(
    shape, {{read.from.x * side, read.from.y * side},
            {read.to.x * side, read.to.y * side}});
  const Whole w = Whole(window.to.x - window.from.x);
  const Whole h = Whole(window.to.y - window.from.y);
  Plane made{w, h, Vector<Float>(w * h, all.value_or(0.0f))};
  if (all) return made;
  Plane plane = coarse(shape, read, lengths.times);
  if (lengths.brush > 0)
    plane = EDGE::grown(plane, lengths.grown, lengths.brush);
  BLUR::across(plane, lengths.weights);
  BLUR::down(plane, lengths.weights);
  const PICTURE::Cell from = RECIPE::grown(near, lengths.blur).from;
  laid(plane, from, window, soft, lengths.side, made);
  return made;
}
