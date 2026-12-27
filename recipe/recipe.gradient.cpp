// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.gradient.hpp"

#include <algorithm>
#include <memory>

#include "recipe.read.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::GRADIENT;

constexpr Float FAR = 1000000.0f;

auto kernel(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Kernel {
  const auto told = [&recipe](STRING::Hot field) {
    return RECIPE::told(recipe, field);
  };
  const Float scale = 1.0f / Float(Whole{1} << place.level);
  const Ends ends = {
    told("ax") * scale, told("ay") * scale, told("bx") * scale,
    told("by") * scale};
  const auto shades = std::make_shared<const Shades>(RECIPE::GRADIENT::shades(
    RECIPE::READ::ramp(recipe, "colours"),
    RECIPE::READ::ticked(recipe, "reverse"),
    RECIPE::READ::ticked(recipe, "clear")));
  return [=, form = Form(told("form")),
          dither = RECIPE::READ::ticked(recipe, "dither")](
           const RECIPE::Field &, RECIPE::Field &to) {
    lay(*shades, form, ends, dither, to);
  };
}

auto end(STRING::Hot id) -> SHEET::Field {
  return {.id = id, .least = -::FAR, .most = ::FAR, .places = 2};
}

auto tick(STRING::Hot id, Float resting) -> SHEET::Field {
  return {.id = id, .kind = SHEET::TICK, .most = 1, .resting = resting};
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = NAME,
      .title = "gradient.title",
      .fields =
        {{.id = "colours", .kind = SHEET::RAMP},
         {.id = "form",
          .kind = SHEET::MARKS,
          .words = {"linear", "radial", "angle", "reflected", "diamond"}},
         ::tick("reverse", 0),
         ::tick("dither", 1),
         ::tick("clear", 1),
         ::end("ax"),
         ::end("ay"),
         ::end("bx"),
         ::end("by")}},
   .use = RECIPE::MAKE,
   .kernel = ::kernel});

}  // namespace

auto PHOTO::RECIPE::GRADIENT::shades(
  const STOPS::Ramp &ramp, Flag reverse, Flag clear) -> Shades {
  const STOPS::Ramp stands = STOPS::sorted(ramp);
  Shades made;
  for (Whole one = 0; one <= Shades::STEPS + 1; ++one) {
    const Whole step = std::min(one, Shades::STEPS);
    const Float place = 100.0f * Float(reverse ? Shades::STEPS - step : step) /
                        Float(Shades::STEPS);
    const TONE::Three colour = STOPS::colour(stands, place);
    made.channels[0][one] = colour.red;
    made.channels[1][one] = colour.green;
    made.channels[2][one] = colour.blue;
    made.channels[3][one] =
      clear ? STOPS::opacity(stands, place) / 100.0f : 1.0f;
  }
  return made;
}
