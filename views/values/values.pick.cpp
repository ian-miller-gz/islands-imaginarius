// SPDX-License-Identifier: AGPL-3.0-or-later
#include "values.pick.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS::VALUES::SAMPLE;
using RECIPE::TONE::Three;

constexpr Float FULL = 255.0f, APART = 2.0f;
constexpr Float LEAST = 0.1f, MOST = 9.99f;
constexpr Float HUED = 0.04f;
constexpr Whole RANGES = 6;

auto number(SHEET::Values &values, STRING::Hot field, Whole page) -> Float & {
  static const SHEET::Sheet &sheet = RECIPE::row("levels")->sheet;
  return values[SHEET::place(sheet, SHEET::find(sheet, field), page, values)];
}

auto three(PICTURE::Colour colour) -> std::array<Float, 3> {
  return {Float(colour.red), Float(colour.green), Float(colour.blue)};
}

void greyed(SHEET::Values &values, std::array<Float, 3> tones) {
  for (Whole one = 0; one < tones.size(); ++one) {
    const Float black = ::number(values, "black", one + 1);
    const Float white = ::number(values, "white", one + 1);
    tones[one] = (tones[one] - black) / std::max(white - black, ::APART);
  }
  if (std::ranges::any_of(
        tones, [](Float tone) { return tone <= 0.0f || tone >= 1.0f; }))
    return;
  const Float grey = RECIPE::TONE::luminosity({tones[0], tones[1], tones[2]});
  for (Whole one = 0; one < tones.size(); ++one) {
    const Float middle = std::log(tones[one]) / std::log(grey);
    ::number(values, "middle", one + 1) =
      std::clamp(std::round(middle * 100.0f) / 100.0f, ::LEAST, ::MOST);
  }
}

}  // namespace

auto PHOTO::VIEWS::VALUES::SAMPLE::levels(
  SHEET::Values values, Pipette pipette, PICTURE::Colour colour)
  -> SHEET::Values {
  const auto tones = ::three(colour);
  if (pipette == GREY) ::greyed(values, tones);
  for (Whole one = 0; one < tones.size(); ++one) {
    Float &black = ::number(values, "black", one + 1);
    Float &white = ::number(values, "white", one + 1);
    if (pipette == BLACK) black = std::min(tones[one], white - ::APART);
    if (pipette == WHITE) white = std::max(tones[one], black + ::APART);
  }
  return values;
}

auto PHOTO::VIEWS::VALUES::SAMPLE::range(PICTURE::Colour colour) -> Whole {
  const auto [red, green, blue] = ::three(colour);
  const RECIPE::TONE::Hue hue =
    RECIPE::TONE::hue({red / ::FULL, green / ::FULL, blue / ::FULL});
  if (hue.chroma < ::HUED) return 0;
  return Whole(std::llround(hue.sixth)) % ::RANGES + 1;
}

auto PHOTO::VIEWS::VALUES::SAMPLE::tone(PICTURE::Colour colour, Whole channel)
  -> Float {
  const auto tones = ::three(colour);
  if (channel > 0) return tones[channel - 1];
  return RECIPE::TONE::luminosity({tones[0], tones[1], tones[2]});
}
