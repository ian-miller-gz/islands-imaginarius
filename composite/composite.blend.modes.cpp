// SPDX-License-Identifier: AGPL-3.0-or-later
#include "composite.blend.mixes.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::COMPOSITE;

constexpr std::array<Mode, MODES> TABLE = {{
  {PICTURE::NORMAL, "blend.normal", 0, "norm"},
  {PICTURE::DISSOLVE, "blend.dissolve", 0, "diss"},
  {PICTURE::DARKEN, "blend.darken", 1, "dark", BLEND::darken},
  {PICTURE::MULTIPLY, "blend.multiply", 1, "mul ", BLEND::multiply},
  {PICTURE::BURN, "blend.burn", 1, "idiv", BLEND::burn},
  {PICTURE::LINEARBURN, "blend.linearburn", 1, "lbrn", BLEND::linearburn},
  {PICTURE::DARKER, "blend.darker", 1, "dkCl", BLEND::darker},
  {PICTURE::LIGHTEN, "blend.lighten", 2, "lite", BLEND::lighten},
  {PICTURE::SCREEN, "blend.screen", 2, "scrn", BLEND::screen},
  {PICTURE::DODGE, "blend.dodge", 2, "div ", BLEND::dodge},
  {PICTURE::ADD, "blend.add", 2, "lddg", BLEND::add},
  {PICTURE::LIGHTER, "blend.lighter", 2, "lgCl", BLEND::lighter},
  {PICTURE::OVERLAY, "blend.overlay", 3, "over", BLEND::overlay},
  {PICTURE::SOFT, "blend.soft", 3, "sLit", BLEND::soft},
  {PICTURE::HARD, "blend.hard", 3, "hLit", BLEND::hard},
  {PICTURE::VIVID, "blend.vivid", 3, "vLit", BLEND::vivid},
  {PICTURE::LINEAR, "blend.linear", 3, "lLit", BLEND::linear},
  {PICTURE::PIN, "blend.pin", 3, "pLit", BLEND::pin},
  {PICTURE::MIX, "blend.mix", 3, "hMix", BLEND::mix},
  {PICTURE::DIFFERENCE, "blend.difference", 4, "diff", BLEND::difference},
  {PICTURE::EXCLUSION, "blend.exclusion", 4, "smud", BLEND::exclusion},
  {PICTURE::SUBTRACT, "blend.subtract", 4, "fsub", BLEND::subtract},
  {PICTURE::DIVIDE, "blend.divide", 4, "fdiv", BLEND::divide},
  {PICTURE::HUE, "blend.hue", 5, "hue ", BLEND::hue},
  {PICTURE::SATURATION, "blend.saturation", 5, "sat ", BLEND::saturation},
  {PICTURE::COLOUR, "blend.colour", 5, "colr", BLEND::colour},
  {PICTURE::LUMINOSITY, "blend.luminosity", 5, "lum ", BLEND::luminosity},
  {PICTURE::PASS, "blend.pass", 6, "pass"},
}};

}  // namespace

auto PHOTO::COMPOSITE::modes() -> const std::array<Mode, MODES>& {
  return ::TABLE;
}
