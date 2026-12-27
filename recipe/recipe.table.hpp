// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.hpp"

namespace PHOTO::RECIPE::TABLE {

struct Table {
  std::array<Float, 257> at;
};

using Tables = std::array<Table, 3>;

auto table(const std::function<Float(Float)> &curve) -> Table;

auto point(Tables tables) -> PICTURE::Point;

auto point(const std::function<Float(Float)> &curve) -> PICTURE::Point;

}  // namespace PHOTO::RECIPE::TABLE
