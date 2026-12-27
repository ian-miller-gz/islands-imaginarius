// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../palette.hpp"
#include "raised/raised.hpp"

namespace PHOTO::VIEWS::COLOUR {

constexpr STRING::Hot NAME = "colour";
using PHOTO::PALETTE::Colour;
using PHOTO::PALETTE::HSV::Mix;

enum Kind { FIRST, SECOND, SWATCH, GIVEN };

struct Subject {
  Kind kind = FIRST;
  Whole document = 0, swatch = 0;
  RAISED::Control at = {};
  Colour colour = {};
  void (*take)(Colour colour) = nullptr;
};

void raise(const Subject &subject);

void aim(Kind hand);

void give(Colour colour);

void give(const Mix &mix);

void call(const String &name);

struct Mark {
  Colour colour;
  Mix mix;
  String name;
};
void back(const Mark &mark);

auto begin() -> Flag;

void end(Flag kept);

void tell();

struct Frames {
  Whole changed = 0, shown = 0;
};
namespace GET {

auto standing() -> Flag;
auto aimed() -> Kind;

auto subject() -> Subject;

auto trial() -> Colour;
auto now() -> Mark;
auto first() -> const Mark &;

auto differs() -> Flag;

auto kept() -> Flag;

auto whole() -> Flag;

auto worn(Whole document) -> PHOTO::PALETTE::Palette;

auto frames() -> Frames;

}  // namespace GET

}  // namespace PHOTO::VIEWS::COLOUR
