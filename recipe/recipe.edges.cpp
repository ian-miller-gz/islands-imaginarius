// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;

constexpr Float STRENGTH = 0.5f;
constexpr Float LEVELS = 4;

struct Rows {
  const Float *from = nullptr, *alpha = nullptr;
  Integer stride = 0;
};

auto straight(const Vector<Float> &from, const Vector<Float> &alpha)
  -> Vector<Float> {
  Vector<Float> made(from.size());
  for (Whole at = 0; at < made.size(); ++at)
    made[at] = alpha[at] > 0 ? from[at] / alpha[at] : 0.0f;
  return made;
}

auto slope(const Rows &rows, Integer at) -> Float {
  const Float mine = rows.from[at];
  const auto seen = [&](Integer step) {
    return rows.alpha[at + step] > 0 ? rows.from[at + step] : mine;
  };
  const Integer down = rows.stride;
  const Float northwest = seen(-down - 1), southeast = seen(down + 1);
  const Float northeast = seen(-down + 1), southwest = seen(down - 1);
  const Float wide =
    northeast - northwest + southeast - southwest + 2.0f * (seen(1) - seen(-1));
  const Float deep = southwest - northwest + southeast - northeast +
                     2.0f * (seen(down) - seen(-down));
  return std::sqrt(wide * wide + deep * deep);
}

void trace(const Rows &rows, Float strength, Float *to, Whole count) {
  for (Whole at = 0; at < count; ++at) {
    const Float slope = ::slope(rows, Integer(at));
    to[at] = (1.0f - std::min(1.0f, strength * slope)) * rows.alpha[at];
  }
}

void laid(const Field &from, Float strength, Field &to) {
  const PICTURE::Window &given = from.window, &made = to.window;
  const Whole stride = Whole(given.to.x - given.from.x);
  const Whole count = Whole(made.to.x - made.from.x);
  const Whole first = Whole(made.from.y - given.from.y) * stride +
                      Whole(made.from.x - given.from.x);
  const auto plane = [&](const Vector<Float> &colour, Vector<Float> &traced) {
    const Vector<Float> flat = ::straight(colour, from.alpha);
    Whole at = first;
    for (Whole next = 0; next < traced.size(); next += count, at += stride)
      ::trace(
        {&flat[at], &from.alpha[at], Integer(stride)}, strength, &traced[next],
        count);
  };
  plane(from.red, to.red);
  plane(from.green, to.green);
  plane(from.blue, to.blue);
  for (Whole next = 0, at = first; next < to.alpha.size(); next += count) {
    std::copy_n(&from.alpha[at], count, &to.alpha[next]);
    at += stride;
  }
}

auto kernel(const PICTURE::Recipe &, const RECIPE::Place &place)
  -> RECIPE::Kernel {
  const Float strength = ::STRENGTH * std::exp2(-Float(place.level) / ::LEVELS);
  return [=](const Field &from, Field &to) { ::laid(from, strength, to); };
}

auto need(
  const PICTURE::Recipe &, const PICTURE::Window &to, const RECIPE::Place &)
  -> PICTURE::Window {
  return {{to.from.x - 1, to.from.y - 1}, {to.to.x + 1, to.to.y + 1}};
}

const Flag filed = RECIPE::offer(
  {.sheet = {.name = "edges", .title = "edges.title", .fields = {}},
   .use = RECIPE::SPREAD,
   .menu = "filter.stylize",
   .rank = 20,
   .kernel = ::kernel,
   .need = ::need});

}  // namespace
