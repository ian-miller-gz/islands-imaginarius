// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.sharpen.hpp"

namespace {
using namespace PHOTO;
namespace BLUR = RECIPE::BLUR;

constexpr Float MIDDLE = 128.0f / 255.0f;

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float radius =
    BLUR::shrunk(RECIPE::told(recipe, "radius"), place.level);
  return [radius](RECIPE::Reader &from, RECIPE::Field &to) {
    RECIPE::Field soft = to, sharp;
    BLUR::gaussian(from, radius, soft);
    RECIPE::read(from, 0, to.window, sharp);
    const auto act = [](Float here, Float round) {
      return ::MIDDLE + here - round;
    };
    RECIPE::SHARPEN::beside(sharp, soft, act, to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "highpass",
      .title = "highpass.title",
      .fields =
        {{.id = "radius",
          .least = 0.1f,
          .most = 250,
          .resting = 10,
          .places = 1,
          .bend = 3}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.other",
   .rank = 10,
   .gather = ::gather});

}  // namespace
