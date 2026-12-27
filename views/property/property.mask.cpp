// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include "../../text.hpp"
#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;

constexpr STRING::Hot BLUR = "blur.gaussian", INVERT = "invert";
constexpr STRING::Hot SMOOTHER = "median", LEVELS = "levels";
constexpr STRING::Hot OUT = "maximum", IN = "minimum";
constexpr Whole DENSITY = 0, FEATHER = 1, SMOOTH = 2, CONTRAST = 3, SHIFT = 4;
constexpr Float FAINTEST = 0.1f;
constexpr Float FULL = 255.0f, WHOLE = 200.0f;

const SHEET::Sheet SHEET = {
  .name = "mask",
  .title = "property.mask",
  .fields = {
    {.id = "density", .most = 100, .resting = 100},
    {.id = "feather", .most = 1000, .places = 1, .bend = 3},
    {.id = "smooth", .most = 100, .bend = 3},
    {.id = "contrast", .most = 99},
    {.id = "shift", .least = -100, .most = 100},
    {.id = ::INVERT, .kind = SHEET::ACT}}};

auto aimed(const Picture &picture) -> const Layer & {
  return PICTURE::layer(picture, picture.aimed);
}

auto got(const Picture &picture) -> SHEET::Values {
  return {
    Float(STACK::percent(::aimed(picture).facts.density)), 0.0f, 0.0f, 0.0f,
    0.0f};
}

auto made(const Picture &picture, const SHEET::Values &values) -> Edit {
  Facts facts = ::aimed(picture).facts;
  facts.density = STACK::kept(Whole(values[::DENSITY]));
  return STACK::changed(picture, {{picture.aimed, std::move(facts)}});
}

auto steeper(Float percent) -> Rule {
  const SHEET::Sheet &sheet = RECIPE::row(::LEVELS)->sheet;
  SHEET::Values values = SHEET::rest(sheet);
  const Float black = percent / ::WHOLE * ::FULL;
  values[SHEET::place(sheet, SHEET::find(sheet, "black"), 0, values)] = black;
  values[SHEET::place(sheet, SHEET::find(sheet, "white"), 0, values)] =
    ::FULL - black;
  return RECIPE::made(::LEVELS, std::move(values));
}

auto want(const Picture &, const SHEET::Values &values) -> BAKE::Want {
  const Float shift = values[::SHIFT];
  if (values[::FEATHER] >= ::FAINTEST)
    return {.rule = RECIPE::made(::BLUR, {values[::FEATHER]})};
  if (values[::SMOOTH] > 0.0f)
    return {.rule = RECIPE::made(::SMOOTHER, {values[::SMOOTH]})};
  if (values[::CONTRAST] > 0.0f) return {.rule = ::steeper(values[::CONTRAST])};
  if (shift == 0.0f) return {};
  return {.rule = RECIPE::made(shift > 0 ? ::OUT : ::IN, {std::abs(shift)})};
}

void acted(Whole document, const String &field) {
  if (field == ::INVERT) static_cast<void>(ADJUST::lay(document, ::INVERT));
}

const Flag filed = PROPERTY::offer(
  PROPERTY::Case{
    .name = "mask",
    .rank = 10,
    .suits = PROPERTY::veiled,
    .head =
      [](const Picture &) {
        return PROPERTY::Head{PHOTO::TEXT::get(::SHEET.title), "mark.mask"};
      },
    .sheet = [](const Picture &) { return &::SHEET; },
    .got = ::got,
    .made = ::made,
    .want = ::want,
    .worked = "act.mask.refined",
    .act = ::acted});

}  // namespace
