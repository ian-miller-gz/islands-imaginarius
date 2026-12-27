// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <array>

#include "split/split.hpp"
#include "views.viewports.hpp"

namespace PHOTO::VIEWS::VIEWPORTS {

using Stands = Map<Whole, std::array<VIEWPORT::Stand, SPLIT::REGIONS>>;

auto stands() -> Stands &;

}  // namespace PHOTO::VIEWS::VIEWPORTS
