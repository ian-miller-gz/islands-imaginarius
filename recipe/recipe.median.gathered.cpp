// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.halo.hpp"
#include "recipe.median.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Window;
using RECIPE::Field;

struct Step {
  Whole at = 0;
  Float part = 0;
};

auto placed(Integer pixel, Whole coarser) -> Float {
  return (Float(pixel) + 0.5f) / Float(Whole{1} << coarser) - 0.5f;
}

auto shrunk(const Window &window, Whole coarser) -> Window {
  const auto first = [&](Integer pixel) {
    return Integer(std::floor(::placed(pixel, coarser)));
  };
  return {
    {first(window.from.x), first(window.from.y)},
    {first(window.to.x - 1) + 2, first(window.to.y - 1) + 2}};
}

auto steps(Integer from, Integer to, Integer first, Whole coarser)
  -> Vector<Step> {
  Vector<Step> made;
  for (Integer pixel = from; pixel < to; ++pixel) {
    const Float place = ::placed(pixel, coarser), low = std::floor(place);
    made.push_back({Whole(Integer(low) - first), place - low});
  }
  return made;
}

auto clear(const Window &window, Whole level) -> Field {
  const Whole count =
    Whole(window.to.x - window.from.x) * Whole(window.to.y - window.from.y);
  const Vector<Float> plane(count, 0.0f);
  return {window, level, plane, plane, plane, plane};
}

auto mixed(const Vector<Float> &plane, Whole wide, const Step &x, const Step &y)
  -> Float {
  const Float *north = &plane[y.at * wide + x.at], *south = north + wide;
  const Float over = north[0] + (north[1] - north[0]) * x.part;
  const Float under = south[0] + (south[1] - south[0]) * x.part;
  return over + (under - over) * y.part;
}

void enlarge(const Field &from, Whole coarser, Field &to) {
  const Window &window = to.window, &less = from.window;
  const auto across = ::steps(window.from.x, window.to.x, less.from.x, coarser);
  const auto down = ::steps(window.from.y, window.to.y, less.from.y, coarser);
  const Whole wide = Whole(less.to.x - less.from.x);
  Whole at = 0;
  for (const Step &y : down)
    for (const Step &x : across) {
      const Float weight = ::mixed(from.alpha, wide, x, y);
      const Float alpha = to.alpha[at];
      const auto lay = [&](const Vector<Float> &plane, Vector<Float> &made) {
        made[at] = std::min(::mixed(plane, wide, x, y) * alpha / weight, alpha);
      };
      if (weight > 0.0f) {
        lay(from.red, to.red);
        lay(from.green, to.green);
        lay(from.blue, to.blue);
      }
      ++at;
    }
}

}  // namespace

void PHOTO::RECIPE::MEDIAN::gathered(Reader &from, Float radius, Field &to) {
  const Window window = to.window;
  const Whole near = shortened(radius, 0);
  Field given;
  if (near > 0 && near <= DIRECT) {
    read(from, 0, grown(window, near), given);
    return laid(given, near, to);
  }
  read(from, 0, window, to);
  if (near == 0) return;
  const Whole coarser = Whole(std::log2(radius / Float(DIRECT / 2)));
  const Whole left = shortened(radius, coarser);
  Field less = ::clear(::shrunk(window, coarser), to.level + coarser);
  read(from, coarser, grown(less.window, left), given);
  laid(given, left, less);
  ::enlarge(less, coarser, to);
}
