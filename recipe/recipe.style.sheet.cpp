// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.style.hpp"

namespace {
using namespace PHOTO;

auto modes() -> const Vector<STRING::Hot> & {
  static const Vector<STRING::Hot> names = {
    "blend.normal",     "blend.dissolve",   "blend.darken",
    "blend.multiply",   "blend.burn",       "blend.linearburn",
    "blend.darker",     "blend.lighten",    "blend.screen",
    "blend.dodge",      "blend.add",        "blend.lighter",
    "blend.overlay",    "blend.soft",       "blend.hard",
    "blend.vivid",      "blend.linear",     "blend.pin",
    "blend.mix",        "blend.difference", "blend.exclusion",
    "blend.subtract",   "blend.divide",     "blend.hue",
    "blend.saturation", "blend.colour",     "blend.luminosity"};
  return names;
}

}  // namespace

auto PHOTO::RECIPE::STYLE::sheet(
  STRING::Hot name, STRING::Hot title, PICTURE::Blend mode, Float opacity,
  Float colour, const Vector<SHEET::Field> &own) -> SHEET::Sheet {
  SHEET::Sheet made{
    .name = name,
    .title = title,
    .fields = {
      {.id = "mode",
       .kind = SHEET::CHOICE,
       .resting = Float(mode),
       .words = ::modes()},
      {.id = "opacity", .resting = opacity},
      {.id = "colour", .kind = SHEET::COLOUR, .resting = colour}}};
  made.fields.insert(made.fields.end(), own.begin(), own.end());
  made.fields.push_back({.id = "shown", .kind = SHEET::TICK, .resting = 1});
  return made;
}
