// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../composite.hpp"

namespace PHOTO::VIEWS::JOIN {

auto begin(Whole document, const COMPOSITE::JOIN::Answer &answer) -> Flag;

struct Told {
  Whole layers = 0;
  Flag altered = false;
  Whole frames = 0;
  Float seconds = 0.0f;
};

namespace GET {

auto told() -> const Told &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::JOIN
