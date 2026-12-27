// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "views.roster.hpp"
#include "../viewport.hpp"

namespace PHOTO::VIEWS::OUTLINE::TIP {

auto veil(auto (*asked)(Whole document)->Flag) -> Flag;

struct Ring {
  VIEWPORT::Point at;
  Float radius = 0;
  Float roundness = 1;
  Float angle = 0;
  Float hardness = 1;
  Flag hard = false;
  Flag square = false;
  Flag film = false;
};

namespace GET {

auto drawn(Whole region) -> std::optional<Ring>;

auto veiled(Whole document) -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::OUTLINE::TIP
