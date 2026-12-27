// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "recipe.hpp"
#include "recipe.noise.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;
using namespace RECIPE::NOISE;
using Word = std::uint32_t;
using Planes = std::array<Vector<Float> Field::*, 3>;

constexpr Word SEEDS = 8;
constexpr Planes PLANES = {&Field::red, &Field::green, &Field::blue};

struct Part {
  Whole at = 0, count = 0;
};

void lay(
  const Field &from, const Run &run, const Part &part,
  Vector<Float> Field::*plane, Field &to) {
  const Float *alpha = &from.alpha[part.at], *old = &(from.*plane)[part.at];
  Float *made = &(to.*plane)[part.at];
  for (Whole x = 0; x < part.count; ++x)
    made[x] = std::clamp(old[x] + run[x] * alpha[x], 0.0f, alpha[x]);
}

struct Grained {
  Grain grain;
  Flag mono = false;

  void operator()(const Field &from, Field &to) const {
    const PICTURE::Window &window = from.window;
    const Whole wide = Whole(window.to.x - window.from.x);
    to.alpha = from.alpha;
    for (Whole at = 0; at < from.alpha.size();) {
      const Whole column = at % wide;
      const Part part = {at, std::min(LONG, wide - column)};
      const Word x = Word(window.from.x) + Word(column);
      run(from, x, Word(window.from.y) + Word(at / wide), part, to);
      at += part.count;
    }
  }

  void run(
    const Field &from, Word x, Word y, const Part &part, Field &to) const {
    Run run;
    Grain one = grain;
    for (Whole channel = 0; channel < PLANES.size(); ++channel) {
      if (channel == 0 || !mono) drawn(one, x, y, run);
      ::lay(from, run, part, PLANES[channel], to);
      one.seed += 2;
    }
  }
};

auto kernel(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Kernel {
  Grained made;
  Grain &grain = made.grain;
  grain.spread = RECIPE::told(recipe, "spread") > 0 ? GAUSSIAN : UNIFORM;
  grain.scale = RECIPE::told(recipe, "amount") / 100.0f /
                Float(Whole{1} << place.level) *
                (grain.spread == GAUSSIAN ? 0.5f : 1.0f);
  grain.seed = Word(RECIPE::told(recipe, "chance")) * SEEDS;
  made.mono = RECIPE::told(recipe, "mono") > 0;
  return made;
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "noise",
      .title = "noise.title",
      .fields =
        {{.id = "amount",
          .least = 0.1f,
          .most = 400,
          .resting = 12.5f,
          .places = 1,
          .bend = 3},
         {.id = "spread",
          .kind = SHEET::CHOICE,
          .words = {"uniform", "gaussian"}},
         {.id = "mono", .kind = SHEET::TICK, .most = 1},
         {.id = "chance", .most = 65535}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.noise",
   .rank = 10,
   .kernel = ::kernel});

}  // namespace
