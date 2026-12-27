// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../picture.hpp"

namespace PHOTO::VIEWS::PICKED {

struct Pick {
  PICTURE::Colour colour;
  Float up = 0;
  Flag began = false;
  Flag ended = false;
  Flag dropped = false;
};

void ask(STRING::Hot page, STRING::Hot line);

void give(STRING::Hot page, const Pick &pick);

auto take(STRING::Hot page) -> std::optional<Pick>;

namespace GET {

auto asked() -> STRING::Hot;

auto line() -> STRING::Hot;

}  // namespace GET

}  // namespace PHOTO::VIEWS::PICKED
