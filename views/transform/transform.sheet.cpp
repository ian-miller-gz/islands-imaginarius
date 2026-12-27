// SPDX-License-Identifier: AGPL-3.0-or-later
#include "transform.sheet.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRANSFORM::act;
using TRANSFORM::NAME;

constexpr Float FAR = 16384, LARGE = 10000, HALF = 180, STEEP = 80;
constexpr Float WHOLE = 100;

auto number(STRING::Hot id, Float most, Float resting = 0) -> SHEET::Field {
  return {
    .id = id, .least = -most, .most = most, .resting = resting, .places = 1};
}

auto sheet() -> SHEET::Sheet & {
  static SHEET::Sheet sheet{
    .name = NAME,
    .title = TRANSFORM::ACT,
    .fields = {
      ::number("x", ::FAR),
      ::number("y", ::FAR),
      ::number("w", ::LARGE, ::WHOLE),
      {.id = "linked", .kind = SHEET::TICK, .resting = 1},
      ::number("h", ::LARGE, ::WHOLE),
      ::number("angle", ::HALF),
      ::number("skew", ::STEEP),
      {.id = "reading",
       .kind = SHEET::CHOICE,
       .words = {"bicubic", "bilinear", "nearest"}},
      {.id = "cancel", .kind = SHEET::ACT},
      {.id = "apply", .kind = SHEET::ACT}}};
  return sheet;
}

void pressed(Whole field) {
  if (field == TRANSFORM::CANCEL) static_cast<void>(TRANSFORM::cancel());
  if (field == TRANSFORM::APPLY) static_cast<void>(TRANSFORM::apply());
}

auto held() -> Flag { return GUI::GET::held(FACE::GET::page(OPTIONS::NAME)); }

}  // namespace

auto PHOTO::VIEWS::TRANSFORM::options() -> const ROSTER::Tool & {
  static const ROSTER::Tool one{
    .name = NAME,
    .options = &::sheet(),
    .got = values,
    .set = set,
    .act = ::pressed};
  return one;
}

void PHOTO::VIEWS::TRANSFORM::dress() {
  if (act().numbered && !::held()) act().numbered = act().pulled = false;
  const GUI::Handle page = FACE::GET::page(OPTIONS::NAME);
  const Flag bent = !numbers();
  const auto [wide, high] = taken();
  ::sheet().fields[W].full = Float(wide);
  ::sheet().fields[H].full = Float(high);
  for (const Part &part : PARTS) {
    const String id = String(NAME) + "." + ::sheet().fields[part.field].id;
    CELLS::dim(page, id.c_str(), bent);
  }
}

void PHOTO::VIEWS::TRANSFORM::renumber(const Box &box) {
  Act &now = act();
  if (now.numbered)
    now.box = box;
  else
    change(box);
  now.numbered = now.pulled = ::held();
}
