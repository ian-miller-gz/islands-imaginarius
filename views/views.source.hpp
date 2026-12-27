// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../tools.hpp"
#include "views.stroke.hpp"

namespace PHOTO::VIEWS::SOURCE {

struct Chosen {
  Whole document = 0;
  VIEWPORT::Point at;
  std::optional<PICTURE::Cell> by;
  Whole onto = 0;
};

void choose(Whole document, VIEWPORT::Point at);

auto from(const STROKE::Press &press, TOOLS::CLONE::Sample sample, Flag aligned)
  -> std::optional<TOOLS::CLONE::From>;

namespace GET {

auto chosen() -> const Chosen &;

auto by(Whole document, VIEWPORT::Point at, Flag aligned) -> PICTURE::Cell;

auto generation() -> Whole;

}  // namespace GET

}  // namespace PHOTO::VIEWS::SOURCE
