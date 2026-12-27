// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::VIEWS::LAYERS {

constexpr Whole LIVE = 25;

struct Told {
  STRING::Hot taker = "";
  Whole first = 0;
  Whole lit = 0;
  Flag lock = false;
  Whole carried = 0;
};

void tell(const Told &told);

void adjust(Whole document, const String &recipe);

auto mark(const String &recipe) -> String;

void blend(Whole way);

namespace GET {

auto told() -> const Told &;

auto ways() -> Whole;

}  // namespace GET

}  // namespace PHOTO::VIEWS::LAYERS
