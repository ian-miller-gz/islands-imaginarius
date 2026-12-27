// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../sheet.hpp"

namespace PHOTO::VIEWS::OWN::FIELDS {

constexpr Whole BEHIND = 27;

auto size(Float resting = 30) -> SHEET::Field;
auto hardness() -> SHEET::Field;
auto opacity() -> SHEET::Field;
auto flow() -> SHEET::Field;
auto strength() -> SHEET::Field;
auto smoothing() -> SHEET::Field;

auto mode(Flag behind = false) -> SHEET::Field;

auto resting(std::string_view id) -> Float;

}  // namespace PHOTO::VIEWS::OWN::FIELDS
