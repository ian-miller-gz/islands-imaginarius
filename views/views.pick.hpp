// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../sheet.hpp"

namespace PHOTO::VIEWS::PICK {

constexpr STRING::Hot NAME = "pick";

struct Choice {
  Whole sample = 1;
  Flag aimed = false;
};

void choose(const Choice &choice);

auto options() -> const SHEET::Sheet &;
void set(const SHEET::Values &values);

namespace GET {

auto choice() -> const Choice &;

auto values() -> SHEET::Values;

auto picks(Flag alt) -> Flag;

struct Ring {
  Flag stands = false;
  PHOTO::PALETTE::Colour now, old;
};
auto ring() -> Ring;

}  // namespace GET

}  // namespace PHOTO::VIEWS::PICK
