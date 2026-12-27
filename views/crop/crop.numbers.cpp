// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "crop.sheet.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWS::CROP::act;
using VIEWS::CROP::choice;
using VIEWS::CROP::Crop;
using VIEWS::CROP::Stand;
namespace CROPS = TOOLS::CROP;

enum Value { SHAPED, WIDE, HIGH, LEANED, LINED };

auto before() -> const Stand & {
  return act().numbered ? act().past.back() : act().now;
}

void renumber(const Stand &stand) {
  if (FRAMING::GET::working()) return;
  if (act().numbered) return void(act().now = stand);
  if (stand == act().now) return;
  VIEWS::CROP::change(stand);
  act().numbered = GUI::GET::held(FACE::GET::page(OPTIONS::NAME));
}

auto sided(Value side, double length) -> Stand {
  Crop crop = ::before().crop;
  const double ratio = VIEWS::CROP::ratio(::before().shape, act().size);
  (side == WIDE ? crop.w : crop.h) = length;
  if (ratio > 0 && side == WIDE) crop.h = length / ratio;
  if (ratio > 0 && side == HIGH) crop.w = length * ratio;
  return VIEWS::CROP::followed(
    ::before(), CROPS::even(CROPS::seated(crop, act().size)));
}

auto shaped(Whole word) -> Stand {
  Stand made = act().now;
  made.shape = {word, false};
  const double ratio = VIEWS::CROP::ratio(made.shape, act().size);
  if (ratio <= 0) return made;
  return VIEWS::CROP::followed(
    made, CROPS::shaped(made.crop, ratio, act().size));
}

auto leaned(double angle) -> Stand {
  const Stand &stand = ::before();
  return VIEWS::CROP::followed(
    stand, CROPS::leaned(stand.crop, angle, act().size));
}

}  // namespace

auto PHOTO::VIEWS::CROP::got() -> SHEET::Values {
  const Crop &crop = act().now.crop;
  return {
    Float(choice().shape.ratio), Float(std::round(crop.w)),
    Float(std::round(crop.h)), Float(crop.angle), Float(choice().lines)};
}

void PHOTO::VIEWS::CROP::set(const SHEET::Values &values) {
  const SHEET::Values then = got();
  const auto changed = [&](Value one) { return values[one] != then[one]; };
  choice().lines = Whole(values[LINED]);
  if (act().document == 0) return;
  if (changed(SHAPED)) return ::renumber(::shaped(Whole(values[SHAPED])));
  for (const Value side : {WIDE, HIGH})
    if (changed(side)) return ::renumber(::sided(side, double(values[side])));
  if (changed(LEANED)) ::renumber(::leaned(double(values[LEANED])));
}
