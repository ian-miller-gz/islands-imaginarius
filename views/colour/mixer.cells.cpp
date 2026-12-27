// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "colour.words.hpp"
#include "mixer.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace HSV = PHOTO::PALETTE::HSV;
namespace MIXER = COLOUR::MIXER;
using COLOUR::Kind;
using HSV::Mix;

constexpr STRING::Hot HEX = "mix.hex";

struct Cell {
  STRING::Hot id = "";
  Float Mix::*part = nullptr;
  Float whole = HSV::HUNDRED;
  Integer most = Integer(HSV::HUNDRED);
};
constexpr Cell CELLED[] = {
  {"mix.h", &Mix::hue, 1.0f, Integer(HSV::ROUND) - 1},
  {"mix.s", &Mix::saturation},
  {"mix.b", &Mix::value}};

auto told(const Cell &cell, const Mix &mix) -> Integer {
  if (cell.part == &Mix::hue) return Integer(HSV::degrees(mix));
  return Integer(HSV::percent(mix.*cell.part));
}

auto given(GUI::Handle page, const Cell &cell, Integer stood) -> Integer {
  Integer number = stood;
  if (GUI::GET::dialled(page, cell.id) && !MIXER::pull().deaf)
    number = Integer(std::lround(GUI::GET::value(page, cell.id)));
  if (MIXER::typed(page, cell.id))
    number = STRING::number<Integer>(
      STRING::trim(String(GUI::GET::text(page, cell.id))), stood);
  return std::clamp<Integer>(number, 0, cell.most);
}

void numbered(GUI::Handle page, Kind hand) {
  for (const Cell &cell : ::CELLED) {
    Mix mix = COLOUR::GET::mix(hand);
    const Integer stood = ::told(cell, mix);
    const Integer number = ::given(page, cell, stood);
    if (number == stood) continue;
    mix.*cell.part = Float(number) / cell.whole;
    COLOUR::mix(hand, mix);
  }
}

void taken(GUI::Handle page) {
  const Kind hand = COLOUR::GET::aimed();
  ::numbered(page, hand);
  COLOUR::Colour colour = COLOUR::GET::held(hand);
  const String text = String(GUI::GET::text(page, ::HEX));
  if (MIXER::typed(page, ::HEX) && COLOUR::WORDS::colour(text, colour))
    COLOUR::give(hand, colour);
  MIXER::leave(page);
}

void shown(GUI::Handle page) {
  const Kind hand = COLOUR::GET::aimed();
  const Mix mix = COLOUR::GET::mix(hand);
  const COLOUR::Colour colour = COLOUR::GET::held(hand);
  for (const Cell &cell : ::CELLED)
    NUMBER::write(page, {cell.id, ::told(cell, mix), 0, cell.most});
  const Flag clear = colour.alpha != PHOTO::PALETTE::WHOLE;
  if (MIXER::editing(page) != ::HEX)
    GUI::set(
      page, ::HEX,
      GUI::Text{"#" + PHOTO::PALETTE::HEX::written(colour, clear)});
  MIXER::note(page);
}

}  // namespace

auto PHOTO::VIEWS::COLOUR::MIXER::cells() -> Part {
  return {::taken, ::shown};
}
