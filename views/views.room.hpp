// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/viewports.hpp>

namespace PHOTO::VIEWS::ROOM {

constexpr Float AIR = 8.0f;
constexpr Float FOOT = 20.0f;
constexpr Float NARROWEST = 240.0f, WIDEST = 420.0f;

struct Box {
  Float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;
};

enum Mode { NORMAL, WORDED, ALONE, MODES };

struct Kept {
  Flag bare = false;
  Whole mode = NORMAL;
  Float column = 0.0f;
};

struct Plan {
  Box words, find, doors, options, strip, regions, column, foot;
  Whole strips = 1;
  Flag headed = true;
};

auto plan(const Box &window, const Kept &kept) -> Plan;

void hide(Flag bare);

void turn(Whole mode);

void widen(Float column);

auto placed(const Box &box) -> GFX::Viewport;

auto boxed(const GFX::Viewport &viewport) -> Box;

auto wide(const String &text, Float size) -> Float;

auto cut(const String &text, Float size, Float room) -> String;

namespace GET {

auto window() -> Box;

auto plan() -> const Plan &;

auto kept() -> const Kept &;

auto top() -> Float;

auto under() -> Float;

}  // namespace GET

}  // namespace PHOTO::VIEWS::ROOM
