// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.blur.radial.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::LINES;

enum Manner { SPIN, ZOOM };

auto middle(const PICTURE::Window &window) -> Spot {
  return {
    double(window.from.x + window.to.x - 1) / 2,
    double(window.from.y + window.to.y - 1) / 2};
}

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Spot middle = ::middle(place.bounds);
  const double amount = double(RECIPE::told(recipe, "amount"));
  const Flag zoom = RECIPE::told(recipe, "way") == Float(::ZOOM);
  return [=](RECIPE::Reader &from, RECIPE::Field &to) {
    const Spot own = ::middle(to.window);
    const RECIPE::RADIAL::Round round{
      middle, RECIPE::RADIAL::turn({own.x - middle.x, own.y - middle.y})};
    averaged(
      from,
      zoom ? RECIPE::RADIAL::zoomed(round, amount / 100.0)
           : RECIPE::RADIAL::spun(round, amount),
      to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "blur.radial",
      .title = "blur.radial.title",
      .fields =
        {{.id = "amount", .least = 1, .most = 100, .resting = 10},
         {.id = "way",
          .kind = SHEET::CHOICE,
          .most = 1,
          .words = {"spin", "zoom"}}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.blur",
   .rank = 40,
   .gather = ::gather});

}  // namespace
