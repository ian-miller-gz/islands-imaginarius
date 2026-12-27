// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../cartridge.hpp"
#include "raised.seat.hpp"

namespace PHOTO::VIEWS::MENU {

constexpr Float AIR = 6.0f;
constexpr Float PITCH = 26.0f;

auto placed(
  const ROOM::Box &row, const ROOM::Box &first, Float wide, Float deep,
  const ROOM::Box &room) -> ROOM::Box;

struct Rest {
  Whole row = NONE;
  Float since = 0.0f;
};

auto opens(const Rest &rest, Float now) -> Flag;

auto closes(const Rest &rest, Float now) -> Flag;

}  // namespace PHOTO::VIEWS::MENU
