// SPDX-License-Identifier: AGPL-3.0-or-later
#include <initializer_list>

#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RAMP::Ramp;
using RECIPE::STOPS::Veil;
using RECIPE::TONE::Three;
namespace HANDS = SESSION::COLOURS::GET;

constexpr Float FULL = 255.0f, HUNDRED = 100.0f;

auto toned(PHOTO::PALETTE::Colour colour) -> Three {
  return {
    Float(colour.red) / ::FULL, Float(colour.green) / ::FULL,
    Float(colour.blue) / ::FULL};
}

auto toned(Whole bits) -> Three {
  using PHOTO::PALETTE::Channel;
  return ::toned(
    PHOTO::PALETTE::Colour{
      Channel(bits >> 16), Channel(bits >> 8), Channel(bits), 255});
}

auto even(
  std::initializer_list<Whole> colours,
  const Vector<Veil> &veils = {{0, 100}, {100, 100}}) -> Ramp {
  Ramp made = {.veils = veils};
  for (const Whole one : colours)
    made.stops.push_back(
      {Float(made.stops.size()) * ::HUNDRED / Float(colours.size() - 1),
       ::toned(one)});
  return made;
}

constexpr std::initializer_list<Whole> ROUND = {
  0xff0000, 0xffff00, 0x00ff00, 0x00ffff, 0x0000ff, 0xff00ff, 0xff0000};

}  // namespace

auto PHOTO::VIEWS::RAMP::ready() -> const std::array<Ready, 8> & {
  static const std::array<Ready, 8> made = {{
    {"ramp.ready.both", BOTH, {}},
    {"ramp.ready.fading", FADING, {}},
    {"ramp.ready.plain", OWN, ::even({0x000000, 0xffffff})},
    {"ramp.ready.dawn", OWN,
     ::even({0x1b1f4b, 0x7a3b6b, 0xf08a5d, 0xffd98a})},
    {"ramp.ready.sea", OWN, ::even({0x04263b, 0x0f7a8a, 0xd9f3e6})},
    {"ramp.ready.copper", OWN,
     ::even({0x3b1a10, 0xc77b4a, 0xfff0dc, 0x8a4a2b, 0x2b120b})},
    {"ramp.ready.spectrum", OWN, ::even(::ROUND)},
    {"ramp.ready.rainbow", OWN,
     ::even(::ROUND, {{0, 0}, {15, 100}, {85, 100}, {100, 0}})}}};
  return made;
}

auto PHOTO::VIEWS::RAMP::worn(Whose whose, const Ramp &own) -> Ramp {
  if (whose == OWN) return own;
  const Three first = ::toned(HANDS::first());
  const Three second = whose == BOTH ? ::toned(HANDS::second()) : first;
  const Float last = whose == BOTH ? ::HUNDRED : 0.0f;
  return {
    {{0, first}, {::HUNDRED, second}}, {{0, ::HUNDRED}, {::HUNDRED, last}}};
}
