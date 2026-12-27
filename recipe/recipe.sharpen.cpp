// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.sharpen.hpp"

namespace {
using namespace PHOTO;
namespace BLUR = RECIPE::BLUR;

constexpr Float RADIUS = 0.6f;
constexpr Whole HALO = 2;

auto need(
  const PICTURE::Recipe &, const PICTURE::Window &to, const RECIPE::Place &)
  -> PICTURE::Window {
  return BLUR::grown(to, 0, ::HALO);
}

auto kernel(const PICTURE::Recipe &, const RECIPE::Place &place)
  -> RECIPE::Kernel {
  const Float sigma = BLUR::shrunk(::RADIUS, place.level);
  return [weights = BLUR::weights(sigma)](
           const RECIPE::Field &from, RECIPE::Field &to) {
    RECIPE::Field near = from, soft = to;
    BLUR::each(near, [&](BLUR::Plane &plane) {
      BLUR::across(plane, weights);
      BLUR::down(plane, weights);
    });
    BLUR::enlarged(near, 0, soft);
    BLUR::enlarged(from, 0, to);
    RECIPE::SHARPEN::beside(to, soft, RECIPE::SHARPEN::Mask{}, to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet = {.name = "sharpen", .title = "sharpen.title", .fields = {}},
   .use = RECIPE::SPREAD,
   .menu = "filter.sharpen",
   .rank = 10,
   .kernel = ::kernel,
   .need = ::need});

}  // namespace
