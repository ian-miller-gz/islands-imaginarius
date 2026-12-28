// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "gradient.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto tick(STRING::Hot id, Float resting) -> SHEET::Field {
  return {.id = id, .kind = SHEET::TICK, .most = 1, .resting = resting};
}

auto other(const SHEET::Values &values) -> Flag {
  const SHEET::Values now = SHEET::held(GRADIENT::sheet(), GRADIENT::got());
  const Whole form = SHEET::find(GRADIENT::sheet(), "form");
  const Whole ends = SHEET::place(GRADIENT::sheet(), form, 0, now);
  return SHEET::place(GRADIENT::sheet(), form, 0, values) != ends ||
         !std::equal(now.begin(), now.begin() + Wide(ends), values.begin());
}

}  // namespace

auto PHOTO::VIEWS::GRADIENT::sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet own = {
    NAME,
    "tool.gradient",
    {{.id = "colours", .kind = SHEET::RAMP},
     {.id = "form",
      .kind = SHEET::MARKS,
      .words = {"linear", "radial", "angle", "reflected", "diamond"}},
     {.id = "mode", .kind = SHEET::CHOICE, .words = ROWS::modes()},
     {.id = "opacity", .least = 1, .resting = 100, .role = SHEET::OPACITY},
     ::tick("reverse", 0),
     ::tick("dither", 1),
     ::tick("clear", 1)}};
  return own;
}

auto PHOTO::VIEWS::GRADIENT::got() -> SHEET::Values {
  const Choice &now = GET::choice();
  SHEET::Values made = {
    0,
    0,
    Float(now.form),
    Float(now.blend),
    Float(now.opacity),
    Float(now.reverse),
    Float(now.dither),
    Float(now.clear)};
  RECIPE::STOPS::put(made, 0, RAMP::worn(now.whose, now.own));
  return made;
}

void PHOTO::VIEWS::GRADIENT::set(const SHEET::Values &values) {
  const auto told = [&values](STRING::Hot id) {
    return SHEET::told(sheet(), values, id);
  };
  Choice now = GET::choice();
  const RAMP::Ramp ramp = RECIPE::STOPS::ramp(values, 0);
  const auto said = RAMP::GET::whose(ramp);
  if (::other(values) || (said && RAMP::GET::standing()))
    now.whose = said.value_or(RAMP::OWN);
  if (now.whose == RAMP::OWN) now.own = ramp;
  now.form = RECIPE::GRADIENT::Form(told("form"));
  now.blend = PICTURE::Blend(told("mode"));
  now.opacity = Whole(told("opacity"));
  now.reverse = told("reverse") > 0.0f;
  now.dither = told("dither") > 0.0f;
  now.clear = told("clear") > 0.0f;
  choose(now);
}
