// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "gradient.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

struct Kept {
  static auto get() -> GRADIENT::Choice { return GRADIENT::GET::choice(); }
  static void set(const GRADIENT::Choice &choice) { GRADIENT::choose(choice); }
  static void parts(GRADIENT::Choice &choice, auto &visit) {
    visit("whose", choice.whose, RAMP::BOTH, RAMP::OWN);
    visit(
      "form", choice.form, RECIPE::GRADIENT::LINEAR,
      RECIPE::GRADIENT::DIAMOND);
    visit("blend", choice.blend, 0, PICTURE::PASS - 1);
    visit("opacity", choice.opacity, 1, 100);
    visit("reverse", choice.reverse, 0, 1);
    visit("dither", choice.dither, 0, 1);
    visit("clear", choice.clear, 0, 1);
  }
};

auto stops(Whole) -> String {
  return RAMP::written(GRADIENT::GET::choice().own);
}

auto stopped(Whole, const String &text) -> Flag {
  GRADIENT::Choice now = GRADIENT::GET::choice();
  now.own = RAMP::read(text);
  GRADIENT::choose(now);
  return true;
}

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tool.gradient")) &&
  SESSION::VALUES::offer(
    {.key = "tool.gradient.stops",
     .first = ::stops(0),
     .get = ::stops,
     .set = ::stopped});

}  // namespace
