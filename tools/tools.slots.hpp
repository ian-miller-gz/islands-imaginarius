// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../cartridge.hpp"

namespace PHOTO::TOOLS::SLOTS {

constexpr Whole COUNT = 18;
constexpr Float WIDE = 28.0f, DEEP = 26.0f;
constexpr Float PITCH = 27.0f, ACROSS = 32.0f;
constexpr Float EDGE = 4.0f;
constexpr Float GAP = 5.0f;

struct Seat {
  Whole slot = NONE, rank = 0, used = NONE;
};

auto next(const Vector<Seat> &tools, Whole hand, Whole slot) -> Whole;

auto shown(const Vector<Seat> &tools, Whole hand, Whole slot) -> Whole;

auto members(const Vector<Seat> &tools, Whole slot) -> Vector<Whole>;

struct Place {
  Float x = 0.0f, y = 0.0f;
  auto operator==(const Place &) const -> Flag = default;
};

struct Laid {
  Vector<Place> places;
  Vector<Float> rules;
  Float deep = 0.0f;
};

auto laid(const Vector<Whole> &filled, Whole columns) -> Laid;

}  // namespace PHOTO::TOOLS::SLOTS
