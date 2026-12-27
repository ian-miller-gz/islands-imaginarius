// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"

namespace PHOTO::VIEWS::PICK {

struct Pulling {
  Flag stands = false;
  VIEWPORT::Cell last;
  Flag window = false;
  COLOUR::Kind hand = COLOUR::FIRST;
  COLOUR::Mark before;
  PHOTO::PALETTE::Colour old;
};

auto pulling() -> const Pulling &;

auto worn(const Pulling &pulling) -> PHOTO::PALETTE::Colour;

void give(const Pulling &pulling, PHOTO::PALETTE::Colour colour);

auto found(const PICTURE::Picture &picture, PICTURE::Cell from, PICTURE::Cell to)
  -> std::optional<PHOTO::PALETTE::Colour>;

}  // namespace PHOTO::VIEWS::PICK
