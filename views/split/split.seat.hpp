// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.room.hpp"

namespace PHOTO::VIEWS::SPLIT {

constexpr Float HEAD = 28.0f, BAR = 8.0f;
constexpr Float LEAST = 96.0f;
constexpr Float SHALLOW = HEAD + LEAST;

struct Parts {
  ROOM::Box upper, bar, lower;
};

auto roomy(const ROOM::Box &whole) -> Flag;

auto asked(const ROOM::Box &whole, Float share) -> Float;

auto held(const ROOM::Box &whole, Float share) -> Float;

auto parted(const ROOM::Box &whole, Float deep, Flag headed = true) -> Parts;

auto body(const ROOM::Box &region, Flag headed = true) -> ROOM::Box;

}  // namespace PHOTO::VIEWS::SPLIT
