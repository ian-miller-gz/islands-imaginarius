// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <utility>

#include "raised/raised.hpp"
#include "views.colour.internal.hpp"
#include "views.palette.cell.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using COLOUR::Mark;
using COLOUR::state;
using COLOUR::Subject;
using PHOTO::PALETTE::Colour;
namespace HANDS = SESSION::COLOURS;

auto control(const Subject &subject) -> RAISED::Control {
  if (subject.kind == COLOUR::FIRST) return {"strip", "strip.first"};
  if (subject.kind == COLOUR::SECOND) return {"strip", "strip.second"};
  if (subject.kind == COLOUR::GIVEN) return subject.at;
  return {
    VIEWS::PALETTE::PAGE, VIEWS::PALETTE::GET::cell(subject.swatch).c_str()};
}

void given(Colour colour) {
  if (state().subject.take != nullptr) state().subject.take(colour);
}

void (*const LAID[])(Colour) = {
  HANDS::first, HANDS::second, [](Colour) {}, ::given};

void laid(Colour colour) {
  const Colour before = COLOUR::GET::trial();
  ::LAID[state().subject.kind](colour);
  state().mark.colour = colour;
  if (colour != before) state().frames.changed = TEXTURE::GET::frame();
}

}  // namespace

auto PHOTO::VIEWS::COLOUR::state() -> Standing & {
  static Standing now;
  return now;
}

void PHOTO::VIEWS::COLOUR::raise(const Subject &subject) {
  state().wanted = subject;
  state().asked = true;
  RAISED::raise(NAME, ::control(subject));
  state().asked = false;
}

void PHOTO::VIEWS::COLOUR::give(Colour colour) {
  if (state().subject.kind == SWATCH) colour.alpha = PHOTO::PALETTE::WHOLE;
  const Mix mix = GET::now().mix;
  ::laid(colour);
  state().mark.mix = PHOTO::PALETTE::HSV::mix(colour, mix);
}

void PHOTO::VIEWS::COLOUR::give(const Mix &mix) {
  ::laid(PHOTO::PALETTE::HSV::colour(mix, GET::trial().alpha));
  state().mark.mix = mix;
}

void PHOTO::VIEWS::COLOUR::call(const String &name) {
  state().mark.name = name;
}

void PHOTO::VIEWS::COLOUR::back(const Mark &mark) {
  ::laid(mark.colour);
  state().mark = mark;
}

auto PHOTO::VIEWS::COLOUR::begin() -> Flag {
  if (!std::exchange(state().asked, false)) return false;
  state().subject = state().wanted;
  state().stands = true;
  if (state().subject.kind == SWATCH) {
    const PHOTO::PALETTE::Swatch taken = swatch(state().subject);
    state().mark = {PHOTO::PALETTE::colour(taken), {}, taken.name};
  }
  if (state().subject.kind == GIVEN) state().mark = {state().subject.colour};
  const Kind kind = state().subject.kind;
  const Colour colour = GET::trial();
  state().mark.mix = kind > SECOND ? PHOTO::PALETTE::HSV::mix(colour, {})
                                   : state().hands[kind].mix;
  state().mark.colour = state().told = colour;
  state().first = state().mark;
  return true;
}
