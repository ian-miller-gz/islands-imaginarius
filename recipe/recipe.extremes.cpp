// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.extremes.hpp"
#include "recipe.halo.hpp"

namespace {
using namespace PHOTO;
using RECIPE::EXTREMES::Which;

auto halo(const PICTURE::Recipe &recipe, const RECIPE::Place &place) -> Whole {
  return RECIPE::shortened(RECIPE::told(recipe, "radius"), place.level);
}

auto need(
  const PICTURE::Recipe &recipe, const PICTURE::Window &to,
  const RECIPE::Place &place) -> PICTURE::Window {
  return RECIPE::grown(to, ::halo(recipe, place));
}

template <Which WHICH>
auto kernel(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Kernel {
  const Whole radius = ::halo(recipe, place);
  return [radius](const RECIPE::Field &from, RECIPE::Field &to) {
    RECIPE::EXTREMES::laid(from, radius, WHICH, to);
  };
}

auto row(STRING::Hot name, STRING::Hot title, Whole rank) -> RECIPE::Row {
  return {
    .sheet =
      {.name = name,
       .title = title,
       .fields = {{.id = "radius", .least = 1, .most = 100, .resting = 1}}},
    .use = RECIPE::SPREAD,
    .menu = "filter.other",
    .rank = rank,
    .need = ::need};
}

template <Which WHICH>
auto offered(STRING::Hot name, STRING::Hot title, Whole rank) -> Flag {
  RECIPE::Row one = ::row(name, title, rank);
  one.kernel = ::kernel<WHICH>;
  return RECIPE::offer(one);
}

const Flag most =
  ::offered<RECIPE::EXTREMES::MOST>("maximum", "maximum.title", 20);
const Flag least =
  ::offered<RECIPE::EXTREMES::LEAST>("minimum", "minimum.title", 30);

}  // namespace
