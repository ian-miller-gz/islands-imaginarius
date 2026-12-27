// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PHOTO::VIEWS::PANEL {

constexpr STRING::Hot PAGE = "tools";
constexpr STRING::Hot PLATE = "tools.panel";

struct Place {
  PHOTO::TOOLS::PANEL::Spot spot = PHOTO::TOOLS::PANEL::FIRST;
};

void stand(const Place &place);

namespace GET {

auto place() -> const Place &;

auto options() -> Float;

}  // namespace GET

}  // namespace PHOTO::VIEWS::PANEL
