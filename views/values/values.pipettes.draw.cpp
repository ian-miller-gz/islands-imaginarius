// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string_view>

#include "../../icons.hpp"
#include "values.pipettes.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;
using PICTURE::Channel;
using PICTURE::Colour;
using RECIPE::CHART::Image;

constexpr STRING::Hot MARK = "pick", RIM = "ink", HELD = "accent";
constexpr Colour DARK = {0, 0, 0, 255}, LIGHT = {255, 255, 255, 255};
constexpr Colour TONES[] = {DARK, {128, 128, 128, 255}, LIGHT};
constexpr Colour INKS[] = {LIGHT, LIGHT, DARK};
constexpr Float SIDE = 20.0f, PITCH = 26.0f, FULL = 255.0f;

auto paths() -> STRING::Hot {
  const auto &drawings = MARKS::GET::drawings();
  const auto at = std::ranges::find(
    drawings, std::string_view(::MARK),
    [](const MARKS::Drawing &one) { return std::string_view(one.name); });
  return at == drawings.end() ? "" : at->paths;
}

auto mixed(Channel under, Channel top, Float part) -> Channel {
  return Channel(
    std::llround(Float(under) + (Float(top) - Float(under)) * part));
}

void marked(Image &image, Whole x, Whole y, Whole side, Colour ink) {
  const Whole own = side * ICONS::SIDE / Whole(::SIDE);
  const Vector<Byte> cover = ICONS::drawn(::paths(), own);
  const Whole air = (side - own) / 2;
  for (Whole at = 0; at < cover.size(); ++at) {
    const Whole place =
      (y + air + at / own) * image.size.w + x + air + at % own;
    if (place >= image.pixels.size()) return;
    Colour &pixel = image.pixels[place];
    const Float part = Float(std::uint8_t(cover[at])) / ::FULL;
    pixel = {
      ::mixed(pixel.red, ink.red, part), ::mixed(pixel.green, ink.green, part),
      ::mixed(pixel.blue, ink.blue, part), pixel.alpha};
  }
}

}  // namespace

void PHOTO::VIEWS::VALUES::PIPETTES::draw(
  Image &image, Float unit, SAMPLE::Pipette held) {
  const Float side = std::round(::SIDE * unit);
  const Float top = Float(image.size.h) - side;
  for (Whole one = 0; one < std::size(::TONES); ++one) {
    const Flag taken = held == SAMPLE::Pipette(one + 1);
    const Float x = std::round(Float(one) * ::PITCH * unit);
    const Float rim = std::max(1.0f, std::floor((taken ? 2.0f : 1.0f) * unit));
    RECIPE::CHART::filled(
      image, {x, top, side, side}, CHART::ink(taken ? ::HELD : ::RIM));
    RECIPE::CHART::filled(
      image, {x + rim, top + rim, side - rim * 2, side - rim * 2},
      ::TONES[one]);
    ::marked(image, Whole(x), Whole(top), Whole(side), ::INKS[one]);
  }
}
