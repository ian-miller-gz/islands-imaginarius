// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::RAMP {

using RECIPE::STOPS::Kind;
using PHOTO::PALETTE::Colour;

struct Made {
  Ramp ramp;
  Whose whose = OWN;
};

struct Pull {
  Flag stands = false;
  Ramp before;
  Whole stop = 0;
};

struct Standing {
  Subject subject;
  Made now, first;
  Made settled;
  Vector<Made> past;
  Kind kind = RECIPE::STOPS::COLOURS;
  Whole stop = 0;
  PHOTO::PALETTE::HSV::Mix mix;
  Pull pull;
  Flag changed = false;
  Flag owed = false;
};
auto state() -> Standing &;

void give(Ramp ramp, Whose whose = OWN);

void tell();

auto undo() -> Flag;

void choose(Kind kind, Whole stop);

void remove();

auto coloured() -> Colour;
void colour(Colour colour);
void colour(const PHOTO::PALETTE::HSV::Mix &mix);

struct Spot {
  Float x = 0.0f, y = 0.0f;
  Flag opened = false, stands = false;
};
auto spot(GUI::Handle page, STRING::Hot board) -> Spot;

void stops(GUI::Handle page);
void colours(GUI::Handle page);
void numbers(GUI::Handle page);
void readied(GUI::Handle page);

void show(GUI::Handle page);

void under(GFX::Pass &pass, const GFX::Viewport &inside);

auto heard(const KEYS::Chord &struck, Flag repeated) -> HEARING::Answer;

}  // namespace PHOTO::VIEWS::RAMP
