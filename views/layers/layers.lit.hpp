// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.internal.hpp"

namespace PHOTO::VIEWS::LAYERS {

struct Lit {
  Whole document = 0, layer = 0;
  Flag lock = false;
  Float left = 0.0f;
};
auto lit() -> const Lit &;

auto lit(const PICTURE::Layer &layer, Flag lock) -> Flag;

void dimmed();

}  // namespace PHOTO::VIEWS::LAYERS
