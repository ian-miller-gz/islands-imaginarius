// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <set>

#include "layers.order.hpp"

namespace PHOTO::VIEWS::LAYERS {

struct Pull {
  Whole document = 0, layer = 0;
  Flag copy = false, free = false;
  Vector<Whole> layers;
  std::set<Whole> held;
  Aim aim;
  PICTURE::Edit edit;
};

auto pulled(const Press &press) -> Pull;

void follow(GUI::Handle page, Pull &pull);

void land(const Pull &pull);

}  // namespace PHOTO::VIEWS::LAYERS
